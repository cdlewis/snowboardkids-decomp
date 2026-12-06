"""Read big-endian ELF32 MIPS object sections and symbols for matching audits."""

import struct
from pathlib import Path


class Elf:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        b = self.data
        assert b[:6] == b"\x7fELF\x01\x02"
        off = struct.unpack_from(">I", b, 32)[0]
        n, names = struct.unpack_from(">HH", b, 48)
        self.headers = [struct.unpack_from(">10I", b, off + 40 * i) for i in range(n)]

        def contents(h):
            return b[h[4] : h[4] + h[5]]

        ss = contents(self.headers[names])
        self.sections = {}
        for i, h in enumerate(self.headers):
            name = ss[h[0] :].split(b"\0")[0].decode()
            self.sections[name] = (i, h, contents(h))
        _, h, syms = self.sections[".symtab"]
        strings = contents(self.headers[h[6]])
        self.symbols = []
        for k in range(0, len(syms), 16):
            no, v, size, info, _other, sec = struct.unpack_from(">IIIBBH", syms, k)
            self.symbols.append(
                {
                    "name": strings[no:].split(b"\0")[0].decode(),
                    "value": v,
                    "size": size,
                    "info": info,
                    "section": sec,
                }
            )

    def word(self, section, offset):
        return struct.unpack_from(">I", self.sections[section][2], offset)[0]
