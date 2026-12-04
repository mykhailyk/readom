"""Synthetic ELF metadata fixtures: no fixture here is an executable boot test."""
import importlib.util
from pathlib import Path
import stat
import struct
import sys
import unittest
spec = importlib.util.spec_from_file_location('koa3_entry_pack', Path(__file__).resolve().parents[1] / 'pack.py')
m = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = m
spec.loader.exec_module(m)

def entry(profile='koa3', extra=b''):
    marker = m.CURRENT_TESTFILE_CONTRACT.replace(b'PW3_', profile.upper().encode() + b'_', 1)
    data = bytearray(88) + marker + extra
    data[:7] = b'\x7fELF\x01\x01\x01'
    struct.pack_into('<HH', data, 16, 2, 40)
    struct.pack_into('<II', data, 24, 4096, 52)
    struct.pack_into('<I', data, 36, 0x05000000)
    struct.pack_into('<HHH', data, 40, 52, 32, 1)
    struct.pack_into('<8I', data, 52, 1, 84, 4096, 4096, len(data)-84, len(data)-84, 5, 4)
    return m.Entry(profile+'-testfile-init', stat.S_IFREG | 0o750, data=bytes(data))

class EntryTests(unittest.TestCase):
    def test_matching_profiles(self):
        for profile in ('pw3', 'koa3'):
            m.verify_preinit_entry(entry(profile), profile)
    def test_wrong_profile_or_path(self):
        for profile in ('pw3', 'unknown'):
            with self.assertRaises(m.Invalid):
                m.verify_preinit_entry(entry(), profile)
    def test_foreign_marker_refused(self):
        with self.assertRaises(m.Invalid):
            m.verify_preinit_entry(entry(extra=m.CURRENT_TESTFILE_CONTRACT), 'koa3')
    def test_untrusted_metadata_or_dynamic_binary(self):
        for change in ('owner', 'writable', 'symlink', 'interpreter'):
            e = entry()
            if change == 'owner': e.uid = 1000
            if change == 'writable': e.mode |= 0o020
            if change == 'symlink': e.mode = stat.S_IFLNK | 0o777
            if change == 'interpreter':
                data = bytearray(e.data); struct.pack_into('<I', data, 52, 3); e.data = bytes(data)
            with self.subTest(change=change), self.assertRaises(m.Invalid):
                m.verify_preinit_entry(e, 'koa3')

    def test_special_permission_bits_refused(self):
        for bit in (stat.S_ISUID, stat.S_ISGID, stat.S_ISVTX):
            e = entry()
            e.mode |= bit
            with self.subTest(bit=oct(bit)), self.assertRaises(m.Invalid):
                m.verify_preinit_entry(e, 'koa3')

    def test_duplicate_koa3_marker_refused(self):
        marker = m.CURRENT_TESTFILE_CONTRACT.replace(b'PW3_', b'KOA3_', 1)
        with self.assertRaises(m.Invalid):
            m.verify_preinit_entry(entry(extra=marker), 'koa3')
