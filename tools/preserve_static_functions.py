#!/usr/bin/env python3
"""Preserve IDO ECOFF static procedure names and sizes before stripping .mdebug.

IDO omits these procedures from .symtab. ECOFF stEnd records contain their
byte sizes and refer back to the corresponding file-local procedure record.
Reuse the assembly processor's ELF reader/writer to keep relocations valid.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / 'asm-processor'))
from asm_processor import ElfFile, Symbol, STB_LOCAL, STT_FUNC


def preserve(path):
    obj = ElfFile(path.read_bytes())
    debug = obj.find_section('.mdebug')
    if debug is None:
        return
    header = obj.fmt.unpack('23I', debug.data[:92])
    functions = []
    for file_index in range(header[18]):
        offset = header[19] + 72 * file_index
        string_base, _, symbol_base, count = obj.fmt.unpack('4I', obj.data[offset + 8:offset + 24])
        records = []
        for index in range(count):
            offset = header[9] + 12 * (symbol_base + index)
            records.append(obj.fmt.unpack('3I', obj.data[offset:offset + 12]))
        for _, size, bits in records:
            if bits >> 26 != 8:  # stEnd
                continue
            start_index = bits & 0xFFFFF
            if start_index >= count:
                continue
            string_index, start, proc_bits = records[start_index]
            if proc_bits >> 26 != 14 or (proc_bits >> 21) & 31 != 1:
                continue  # stStaticProc in scText
            offset = header[15] + string_base + string_index
            name = obj.data[offset:obj.data.index(b'\0', offset)].decode('latin1')
            text = obj.find_section('.text')
            if not size or start + size > len(text.data):
                raise ValueError(f'{path}: invalid procedure range for {name}')
            functions.append((name, start, size, text.index))
    if not functions:
        return
    symbols = list(obj.symbol_entries)
    for name, start, size, section in functions:
        existing = [s for s in symbols if s.name == name and s.st_shndx == section and s.st_value == start]
        if existing:
            for symbol in existing:
                if symbol.st_size not in (0, size):
                    raise ValueError(f'{path}: conflicting size for {name}')
                symbol.st_type = STT_FUNC
                symbol.st_size = size
        else:
            name_offset = len(obj.sym_strtab.data)
            obj.sym_strtab.data += name.encode('latin1') + b'\0'
            symbols.append(Symbol.from_parts(obj.fmt, name_offset, start, size,
                                             STT_FUNC, 0, section, obj.sym_strtab, name))
    symbols.sort(key=lambda s: s.st_bind != STB_LOCAL)
    for index, symbol in enumerate(symbols):
        symbol.new_index = index
    for section in obj.sections:
        if hasattr(section, 'relocations'):
            for relocation in section.relocations:
                relocation.sym_index = obj.symbol_entries[relocation.sym_index].new_index
            section.data = b''.join(r.to_bin() for r in section.relocations)
    obj.symtab.data = b''.join(s.to_bin() for s in symbols)
    obj.symtab.sh_info = sum(s.st_bind == STB_LOCAL for s in symbols)
    obj.write(str(path))


if __name__ == '__main__':
    for argument in sys.argv[1:]:
        preserve(Path(argument))
