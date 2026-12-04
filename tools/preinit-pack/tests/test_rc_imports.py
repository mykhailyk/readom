"""Archive metadata tests; do not execute or claim Android init imports."""
import importlib.util
from pathlib import Path
import stat
import sys
import unittest
spec=importlib.util.spec_from_file_location('rc_pack',Path(__file__).resolve().parents[1]/'pack.py')
m=importlib.util.module_from_spec(spec);sys.modules[spec.name]=m;spec.loader.exec_module(m)
def file(name,text='',mode=stat.S_IFREG|0o644):
    return m.Entry(name,mode,data=text.encode())
class ImportTests(unittest.TestCase):
    def verify(self,entries,props=None):
        return m.verify_rc_imports(entries,'/main.rc',props or {})
    def test_files_directories_and_explicit_properties(self):
        entries=[file('main.rc','import /init.${ro.hardware}.rc\nimport /etc/init\n'),file('init.koa3.rc'),file('etc',mode=stat.S_IFDIR|0o755),file('etc/init',mode=stat.S_IFDIR|0o755),file('etc/init/a.rc'),file('etc/init/ignored.txt')]
        graph=self.verify(entries,{'ro.hardware':'koa3'})
        self.assertEqual(graph['/etc/init'],['/etc/init/a.rc'])
        self.assertIn('/init.koa3.rc',graph)
    def test_missing_and_cycles_refused(self):
        for entries in ([file('main.rc','import /missing.rc')],[file('main.rc','import /a.rc'),file('a.rc','import /main.rc')]):
            with self.assertRaises(m.Invalid): self.verify(entries)
    def test_unsafe_or_unresolved_paths_refused(self):
        for path in ('relative.rc','/../a.rc','/a/./b.rc','//a.rc','/a.rc /b.rc','/${unknown}.rc'):
            with self.subTest(path=path),self.assertRaises(m.Invalid):
                self.verify([file('main.rc','import '+path)])
    def test_unsafe_property_refused(self):
        with self.assertRaises(m.Invalid): self.verify([file('main.rc','import /${model}.rc')],{'model':'../escape'})
    def test_untrusted_owner_mode_and_symlinks_refused(self):
        for change in ('owner','mode','link'):
            entry=file('main.rc')
            if change=='owner': entry.uid=1000
            if change=='mode': entry.mode|=0o020
            if change=='link': entry.mode=stat.S_IFLNK|0o777
            with self.subTest(change=change),self.assertRaises(m.Invalid): self.verify([entry])
    def test_duplicate_paths_refused(self):
        with self.assertRaises(m.Invalid): self.verify([file('main.rc'),file('main.rc')])

    def test_import_cannot_traverse_a_symlink_parent(self):
        entries=[file('main.rc','import /etc/a.rc'),file('etc',mode=stat.S_IFLNK|0o777),file('etc/a.rc')]
        with self.assertRaises(m.Invalid): self.verify(entries)

    def test_reviewed_vendor_alias_only_when_explicit(self):
        entries=[file('main.rc','import /vendor/a.rc'),file('vendor','/system/vendor',stat.S_IFLNK|0o644),file('system',mode=stat.S_IFDIR|0o755),file('system/vendor',mode=stat.S_IFDIR|0o755),file('system/vendor/a.rc')]
        with self.assertRaises(m.Invalid): self.verify(entries)
        entries[3].gid=2000  # Reviewed root:shell, non-writable vendor directory.
        graph=m.verify_rc_imports(entries,'/main.rc',{},vendor_alias=True)
        self.assertIn('/system/vendor/a.rc',graph)
        entries[1].data=b'/outside'
        with self.assertRaises(m.Invalid): m.verify_rc_imports(entries,'/main.rc',{},vendor_alias=True)
    def test_alias_shadow_entry_refused(self):
        entries=[file('main.rc','import /vendor/a.rc'),file('vendor','/system/vendor',stat.S_IFLNK|0o644),file('system',mode=stat.S_IFDIR|0o755),file('system/vendor',mode=stat.S_IFDIR|0o755),file('system/vendor/a.rc'),file('vendor/a.rc')]
        with self.assertRaisesRegex(m.Invalid,'shadows vendor alias'): m.verify_rc_imports(entries,'/main.rc',{},vendor_alias=True)

    def test_hal_version_paths(self):
        graph=self.verify([file('main.rc','import /android.hardware.light@2.0-service.rc'),file('android.hardware.light@2.0-service.rc')])
        self.assertIn('/android.hardware.light@2.0-service.rc',graph)
