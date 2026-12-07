# Matching ELF function metadata

ROM matching does not verify ELF symbol completeness. At decomp commit
`3dbcdcc3575e8073d435cf50d03ae77da609ae7e`, IDO emitted static procedure
names and sizes in ECOFF `.mdebug`, but omitted their ELF `.symtab` entries.
The assembly processor's postprocessing returns early for files without
`GLOBAL_ASM`; even when it does convert static symbols, their sizes are zero.
Some libultra objects also deliberately compile directly with IDO. The Makefile
then removes `.mdebug` with objcopy. The linker receives no callback function
symbol to preserve; there is no later linker stripping step responsible for it.

`tools/preserve_static_functions.py` now runs before `.mdebug` removal on the
shared build path. It reads `stStaticProc` and corresponding `stEnd` records,
adds local `STT_FUNC` entries, and fills sizes of already converted entries.
Procedure sizes come from the compiler, not guesses based on the next symbol
or section padding. Symbol reordering updates relocation indices. Neither C
visibility nor generated instructions change. No regional addresses are
hardcoded. The Python tool uses the existing assembly processor ELF reader and
writer; it does not modify that dependency or require another package.

## Verification

All three clean `./tools/build-and-verify.sh --version REGION` builds pass their
original ROM SHA1 checks. Final ELF entries are `LOCAL FUNC DEFAULT`:

| Region | proutSprintf | Size | _Putfld | Size |
| --- | --- | --- | --- | --- |
| US | 0x800A3500 | 0x24 | 0x800A92B0 | 0x670 |
| JP | 0x800A2DF0 | 0x24 | 0x800A8BA0 | 0x670 |
| PAL | 0x800A3340 | 0x24 | 0x800A9280 | 0x670 |

The actual `snowboardkids-recomp-syms/scripts/generate_symbols.py` was run for
all three ELFs with an empty manual function list and the local N64Recomp binary
(revision `81213c1831fab2521a6a5459c67b63437d67e253`). All callbacks and `_Putfld`
appear automatically. N64Recomp intentionally suffixes local names with ROM
addresses, for example `proutSprintf_000A3F40` for PAL. The ELF itself retains
exactly `proutSprintf`. The generated nonempty function ranges have no duplicate
starts or overlaps in any region. This verification ran on Linux; a macOS host
build was not run. The shared metadata path has no host-specific commands.

Regression check:

```sh
python3 -m unittest discover -s tools -p test_preserve_static_functions.py
```

This compiles the real callback with IDO and checks visibility, size, unchanged
text bytes and relocation targets, idempotence, and recovery of an existing
zero-sized local symbol.

## Manual override audit

The audited lists are the US, JP, and PAL `manual_symbols.toml` files in the
available `snowboardkids-recomp-syms` checkout. No external checkout was edited.
Remove these overrides when adopting the new ELFs:

| Regions | Overrides | Finding |
| --- | --- | --- |
| US, JP | sprintf_text_0000 | Missing static callback metadata; now proutSprintf |
| PAL | proutSprintf | Same missing metadata |
| US, JP, PAL | _Putfld | Missing static metadata; exact 0x670 size restored |
| US, JP | _decodeChunk, _pullSubFrame, _getVol | Missing static metadata; exact sizes 0x12C, 0x298, 0xB0 restored |
| US, JP | _Genld | Missing static metadata plus an overbroad manual range |

The `_Genld` procedure is **0x568**, not 0x570. The following 8 bytes form the
separate static `_Ldunscale` stub, now exposed automatically too. The legacy
0x570 override would overlap that new function; remove it rather than retaining
its old size. These names will also receive N64Recomp's normal local suffixes.
Downstream patches that reference old manual names must account for the rename.

Two US entries remain compatibility overrides, not compiler metadata omissions:

| Override | Range | Actual containing function |
| --- | --- | --- |
| MusFxBankSetCurrent | 0x80072104 + 0x10 | Interior of requestMusicSequenceBank (starts 0x800720E4) |
| __rmonPanic | 0x800A69C4 + 0x50 | Interior of __osException |

Those legacy names in `symbol_addrs.txt` do not identify independent C functions
at those addresses. Do not fabricate ELF function metadata for them. Retain
these two overrides pending a separate downstream usage audit: symbol generation
alone cannot establish whether recomp patches or compatibility code still need
the extra entries. They are the only audited overrides not made redundant by
this metadata fix; their runtime necessity has not been demonstrated here.

US and JP avoided the PAL failure because their existing callback overrides
already supplied the otherwise missing indirect-call entries.
