"""Archive metadata fixtures only; no synthetic ELF/policy here proves boot."""
import hashlib
import stat
import struct
import unittest
from test_koa3_entry import m, entry


def fixture():
    native = entry()
    records = {
        'init': native.data,
        'koa3-init-check': native.data + b'/koa3-testdata.conf\0sys.koa3.storage_ready\0sys.koa3.hardware_ready\0',
        'default.prop': b'ro.secure=1\nro.adb.secure=1\n',
        'init.koa3-main.rc': b'import /init.koa3-storage.rc\nimport /init.koa3.rc\non property:sys.koa3.storage_ready=1 && property:sys.koa3.hardware_ready=1\n    class_start main\n',
        'init.koa3-storage.rc': b'on fs\n    restorecon /koa3-init-check\nservice koa3-init-check /koa3-init-check storage\n    disabled\n    oneshot\nservice koa3-interface-check /koa3-init-check interfaces\n    disabled\n    oneshot\n',
        'init.koa3.rc': b'# board rc fixture\n',
        'ueventd.koa3.rc': b'# device metadata fixture\n',
        'fstab.koa3': b'/dev/block/dm-1 /system ext4 ro,noload,nodev,noatime wait\n/dev/block/dm-2 /data ext4 noatime,nosuid,nodev,errors=remount-ro,data=ordered,barrier=1 wait,notrim\n',
        'sepolicy': struct.pack('<I', 0xf97cff8c) + b'not-a-runtime-policy',
        'plat_file_contexts': b'# fixture\n',
        'nonplat_file_contexts': b'/koa3-init-check u:object_r:koa3_init_check_exec:s0\n',
        'plat_property_contexts': b'# fixture\n',
        'nonplat_property_contexts': b'# fixture\n',
    }
    result = [native] + [m.Entry(n, stat.S_IFREG | (0o750 if n in ('init', 'koa3-init-check') else 0o644), data=d) for n, d in records.items()]
    result += [m.Entry(n, stat.S_IFDIR | 0o755) for n in ('dev','proc','sys','system')]
    return result + m.log_nodes()


def manifest(entries):
    return {e.name: hashlib.sha256(e.data).hexdigest() for e in entries if stat.S_ISREG(e.mode)}


class RamdiskTests(unittest.TestCase):
    def verify(self, entries, hashes=None):
        return m.verify_ramdisk(entries, 'koa3', expected_hashes=manifest(entries) if hashes is None else hashes)

    def test_complete_metadata(self):
        self.assertIn('koa3-init-check', self.verify(fixture()))

    def test_usb_comment_is_not_an_import(self):
        entries = fixture()
        main = next(e for e in entries if e.name == 'init.koa3-main.rc')
        main.data += b'    # legacy init.koa3.usb.rc is disabled\n'
        self.verify(entries)
        main.data += b'import /init.koa3.usb.rc\n'
        with self.assertRaisesRegex(m.Invalid, 'USB'):
            self.verify(entries)

    def test_requires_explicit_manifest(self):
        with self.assertRaisesRegex(m.Invalid, 'manifest'):
            m.verify_ramdisk(fixture(), 'koa3')

    def test_missing_required_inputs(self):
        for name in ('init','koa3-init-check','koa3-testfile-init','sepolicy','fstab.koa3','nonplat_file_contexts'):
            with self.subTest(name=name), self.assertRaises(m.Invalid):
                self.verify([e for e in fixture() if e.name != name])

    def test_duplicate_and_bad_paths(self):
        for name in ('init', '../extra', '/extra', 'extra//file', 'extra\nfile'):
            entries = fixture() + [m.Entry(name, stat.S_IFREG | 0o644, data=b'bad')]
            with self.subTest(name=name), self.assertRaises(m.Invalid):
                self.verify(entries)

    def test_changed_input(self):
        entries = fixture()
        hashes = manifest(entries)
        entries[0].data += b'changed'
        with self.assertRaisesRegex(m.Invalid, 'changed'):
            self.verify(entries, hashes)

    def test_unsafe_modes_owners_and_links(self):
        for change in ('owner', 'setuid', 'writable', 'symlink', 'raw-node'):
            entries = fixture()
            e = entries[0]
            if change == 'owner': e.uid = 1000
            if change == 'setuid': e.mode |= stat.S_ISUID
            if change == 'writable': e.mode |= 0o002
            if change == 'symlink': entries.append(m.Entry('other', stat.S_IFLNK | 0o777, data=b'../init'))
            if change == 'raw-node': entries.append(m.Entry('dev/raw', stat.S_IFBLK | 0o600, rdevmajor=179))
            with self.subTest(change=change), self.assertRaises(m.Invalid):
                self.verify(entries)

    def test_foreign_profile_and_config(self):
        for name in ('pw3-testfile-init','fstab.pw3','koa3-preinit.conf','koa3-testdata.conf','pw3-testmap.bin'):
            with self.subTest(name=name), self.assertRaises(m.Invalid):
                self.verify(fixture() + [m.Entry(name, stat.S_IFREG | 0o644, data=b'foreign')])

    def test_gates_identity_security_properties(self):
        for name, old, new in (
            ('init.koa3-main.rc', b'property:sys.koa3.hardware_ready=1', b'property:sys.koa3.hardware_ready=0'),
            ('init.koa3-storage.rc', b'/koa3-init-check storage', b'/system/bin/koa3-init-check storage'),
            ('koa3-init-check', b'sys.koa3.storage_ready', b'sys.pw3.storage_ready'),
            ('default.prop', b'ro.adb.secure=1', b'ro.adb.secure=0'),
            ('default.prop', b'ro.secure=1', b'ro.secure=1\nsys.koa3.hardware_ready=1'),
            ('nonplat_file_contexts', b'koa3_init_check_exec', b'rootfs'),
        ):
            entries = fixture()
            target = next(e for e in entries if e.name == name)
            target.data = target.data.replace(old, new)
            with self.subTest(name=name), self.assertRaises(m.Invalid):
                self.verify(entries)

    def test_wrong_profile(self):
        for profile in ('pw3', 'unknown'):
            with self.subTest(profile=profile), self.assertRaises(m.Invalid):
                m.verify_ramdisk(fixture(), profile, expected_hashes=manifest(fixture()))


class ConfiguredTests(unittest.TestCase):
    def inputs(self):
        config={'koa3-preinit.conf': b'externally-validated-config', 'koa3-testdata.conf': b'externally-validated-data'}
        return fixture()+[m.Entry(n,stat.S_IFREG|0o400,data=d) for n,d in config.items()],config

    def verify(self,entries,configuration,hashes=None):
        return m.verify_configured_koa3_ramdisk(entries,configuration=configuration,
                                               expected_hashes=manifest(entries) if hashes is None else hashes)

    def test_exact_explicit_inputs(self):
        entries,config=self.inputs()
        self.verify(entries,config)
        with self.assertRaises(m.Invalid): m.verify_ramdisk(entries,'koa3',expected_hashes=manifest(entries))

    def test_no_runtime_receipt_or_foreign_profile(self):
        for name in ('pw3-testmap.bin','pw3-preinit.conf','pw3-testfile-init'):
            entries,config=self.inputs()
            with self.subTest(name=name),self.assertRaises(m.Invalid):
                self.verify(entries+[m.Entry(name,stat.S_IFREG|0o400,data=b'forbidden')],config)

    def test_bad_metadata_duplicates_paths_and_changed_inputs(self):
        for change in ('writable','executable','owner','group','symlink','duplicate','path','changed','hash'):
            entries,config=self.inputs();e=entries[-1];hashes=manifest(entries)
            if change=='writable':e.mode=stat.S_IFREG|0o600
            if change=='executable':e.mode=stat.S_IFREG|0o500
            if change=='owner':e.uid=1000
            if change=='group':e.gid=1000
            if change=='symlink':e.mode=stat.S_IFLNK|0o400
            if change=='duplicate':entries.append(e)
            if change=='path':e.name='../koa3-testdata.conf'
            if change=='changed':e.data+=b'changed'
            if change=='hash':hashes[e.name]='0'*64
            with self.subTest(change=change),self.assertRaises(m.Invalid):self.verify(entries,config,hashes)

    def test_missing_or_ambiguous_external_inputs(self):
        entries,config=self.inputs()
        for bad in ({},{'koa3-preinit.conf':b'x'},dict(config,foreign=b'x'),dict(config,**{'koa3-testdata.conf':b''})):
            with self.subTest(bad=bad),self.assertRaises(m.Invalid):self.verify(entries,bad)
