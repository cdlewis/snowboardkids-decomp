# Native menu assets and renderer semantics

The ROM-backed settings handoff dated 2026-12-02 inspected decomp revision
`7034de13623519f6c13a3f080a99cde7a0bb229d`. Its regional extraction comparisons
and artwork previews support the proposed names in `tools/asset_names.yaml`
and per-entry observations in `tools/menu_asset_entries.yaml`. These are purpose
names, not recovered original identifiers. The handoff's `rom-menu-assets.md`
and `retro-settings-validation.md` belong to the consumer; their screenshots and
GPU comparisons are not reproduced by this repository's tests.

`MENU_FONT_WIDE` (US 0x593D10, JP 0x588340) and `MENU_FONT_NARROW`
(US 0x598A70, JP 0x58D060) contain the 16x16 and 8x16 menu alphabets.
`MENU_LOGO_BACKGROUND` (US 0x59DFE0, JP 0x592890) is the repeating tilemap;
its artwork differs by region. A selected frontend atlas agreeing across regions
does not establish equality of every glyph, palette or packed bank byte.
The compact ASCII atlas is entry 0 of mixed bank `_2427D0`, a separate 64x64
image with 8x8 cells rendered by `menu_render_utils.c`.

In `menu_renderer.c`, `fontVariant` zero selects `fontBank` and a 16-pixel
advance. Every nonzero byte selects `fontBank + 1` and an 8-pixel advance.
Script wrappers take the low byte of their signed 32-bit selector using the
existing big-endian byte access. The parameter is not a colour palette.
`drawMenuColoredGlyph` separately resolves `paletteIndex` through
`SPRITE_PALETTE_INDEX`; script `{COLOR:n}` changes that index. Scale/intensity
multiplies RGB brightness separately from palette selection and alpha bits.
`drawMenuGlyph` uses the entry's own palette. Font palettes 0, 3 and 7 have the
observed roles recorded in the manifest; these roles do not apply to other banks.
Handles remain context-dependent: the wide font loads at 0x22 in character/course
selection and at 0x29 in main-menu/training flows.

The course-preview border uses entries 51–58 of `_5A1ED0`. Its left/top pieces
are 16 pixels thick, right/bottom pieces 8 pixels, and the edges repeat every
16 pixels. See `drawCharacterSelectCoursePreviewFrame` for actual assembly.
A host's 40x40 nine-slice image, button crops, black backing, disabled pixels,
font tinting and resized percent sign are adaptations, not native assets.
The prompt frames' original animation consumer and tick source remain unresolved;
the frontend's eight ticks per frame at 30 Hz is not native timing metadata.
Mixed-bank identities and `AssetTable.unk0` remain unresolved.

The handoff's glyph previews identify `+`, `=` and `@` as indices 0x29, 0x2F
and 0x31. They are already owned by `tools/charmap.txt`; the text-converter
regression pins their exact values and round trip. Existing Japanese mappings
are retained; this change supplies no new speculative Unicode transcriptions.

Tilemap cell zero is empty. Other cells reference tile-table entries whose image
indices are one-based; flip bit 0 reverses X and bit 1 reverses Y. The existing
parser validates bounds and empty-image references, and preview composition
applies the flips. Compressed assets have a four-byte output size followed by a
one-byte flags field: the encoded payload starts at byte 5 even though the game
DMA-reads eight bytes. Do not use a padded C structure size as the payload offset.

US editable bundles migrate through `tools/asset_name_migration.py`, which checks
all packed sections and retains a backup. This helper is still US-only. The JP
configuration and shared source names are migrated explicitly; selected JP typed
assets use `assets.jp/readable/`, with staging in `build/jp/asset-staging/`.
Extraction checks each selected original packed bank, including compression
metadata and unused tails, before installing a missing manifest. It preserves
existing JP manifests/images and never writes US bundles. The regional packer
reuses `readable_assets.py`, not a new decoder. Full ROM checks remain separate
from these bank checks.

Run the ROM-free `test_asset_layout.py`, `test_textconv.py`,
`test_huffman_asset.py`, and `test_readable_assets.py` suites with unittest
discovery under `tools`. With the legally supplied ROMs and build dependencies,
run `./tools/build-and-verify.sh --version jp`, followed by `--version us`.
For explicit regional packed-byte checks run
`python3 tools/verify_menu_assets.py`; it requires both configured ROMs and
does not import the frontend. Recomp pin updates, metadata generation, host
builds and private rendered comparisons belong to the consumer repository.
