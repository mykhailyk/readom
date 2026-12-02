"""KOA3 metadata acceptance does not imply a complete boot package."""
import importlib.util
from pathlib import Path
import stat
import sys
import unittest
spec = importlib.util.spec_from_file_location('koa3_pack', Path(__file__).resolve().parents[1] / 'pack.py')
m = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = m
spec.loader.exec_module(m)
FSTAB = b'/dev/block/dm-1 /system ext4 ro,noload,nodev,noatime wait\n/dev/block/dm-2 /data ext4 noatime,nosuid,nodev,errors=remount-ro,data=ordered,barrier=1 wait,notrim\n'
class Koa3FstabTests(unittest.TestCase):
    def entries(self, data=FSTAB, name='fstab.koa3'):
        return [m.Entry(name, stat.S_IFREG | 0o644, data=data)]
    def test_exact_profile(self):
        m.verify_ramdisk_fstab(self.entries(), 'koa3')
    def test_wrong_profile(self):
        for profile in ('pw3', 'other'):
            with self.assertRaises(m.Invalid):
                m.verify_ramdisk_fstab(self.entries(), profile)
    def test_unsafe_changes(self):
        for data in (FSTAB.replace(b'ro,noload', b'rw,noload'), FSTAB.replace(b'dm-2', b'mmcblk0p4'), FSTAB.replace(b'wait,notrim', b'wait,formattable')):
            with self.assertRaises(m.Invalid):
                m.verify_ramdisk_fstab(self.entries(data), 'koa3')
    def test_wrong_hardware_filename(self):
        with self.assertRaises(m.Invalid):
            m.verify_ramdisk_fstab(self.entries(name='fstab.pw3'), 'koa3')

    def test_missing_empty_or_duplicate_fstab(self):
        for entries in ([], self.entries(b''), self.entries() * 2):
            with self.assertRaises(m.Invalid):
                m.verify_ramdisk_fstab(entries, 'koa3')
    def test_empty_foreign_fstab_rejected(self):
        entries = self.entries() + self.entries(b'', name='fstab.pw3')
        with self.assertRaises(m.Invalid):
            m.verify_ramdisk_fstab(entries, 'koa3')
