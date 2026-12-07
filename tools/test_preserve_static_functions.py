"""Regression checks using IDO's actual ECOFF procedure records."""
import importlib.util
import platform
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('preserve', ROOT / 'tools/preserve_static_functions.py')
metadata = importlib.util.module_from_spec(spec)
spec.loader.exec_module(metadata)


class StaticFunctionMetadataTest(unittest.TestCase):
    def test_callback_bytes_relocations_visibility_size_and_idempotence(self):
        host = 'macos' if platform.system() == 'Darwin' else 'linux'
        compiler = ROOT / f'tools/ido-recomp/{host}/cc'
        if not compiler.exists():
            self.skipTest('requires the host IDO compiler')
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'sprintf.o'
            subprocess.run([str(compiler), '-c', '-mips2', '-G', '0', '-non_shared',
                            '-O2', '-o', str(path), str(ROOT / 'src/ultra/libc/sprintf.c')], check=True)
            before = metadata.ElfFile(path.read_bytes())
            self.assertIsNone(before.find_symbol('proutSprintf'))

            def relocations(obj):
                return [(section.name, r.r_offset, r.rel_type,
                         obj.symbol_entries[r.sym_index].name)
                        for section in obj.sections if hasattr(section, 'relocations')
                        for r in section.relocations]

            metadata.preserve(path)
            after = metadata.ElfFile(path.read_bytes())
            callback, = [s for s in after.symbol_entries if s.name == 'proutSprintf']
            self.assertEqual((callback.st_value, callback.st_size, callback.st_type,
                              callback.st_bind), (0, 0x24, metadata.STT_FUNC, metadata.STB_LOCAL))
            self.assertEqual(before.find_section('.text').data, after.find_section('.text').data)
            self.assertEqual(relocations(before), relocations(after))
            first = path.read_bytes()
            metadata.preserve(path)
            self.assertEqual(first, path.read_bytes())
            # Also exercise the zero-sized local symbols produced by asm-processor.
            callback.st_size = 0
            after.symtab.data = b''.join(s.to_bin() for s in after.symbol_entries)
            after.write(str(path))
            metadata.preserve(path)
            restored = metadata.ElfFile(path.read_bytes())
            self.assertEqual([s.st_size for s in restored.symbol_entries
                              if s.name == 'proutSprintf'], [0x24])


if __name__ == '__main__':
    unittest.main()
