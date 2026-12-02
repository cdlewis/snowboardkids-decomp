# Host asset metadata

Run `python3 tools/asset_layout.py --version us --out /tmp/menu-us.json`
(or `--version jp`) from any directory. This read-only exporter requires Python
and PyYAML, but neither Splat nor ROMs. It reads the repository's regional YAML
configuration; it never opens editable assets or generated linker files.

Schema version 1 contains `region` and `segments`. Each segment has `name`,
`type`, integer `rom_start` and exclusive `rom_end`, `compression`,
`image_format`, and exclusive-end `ci8_entry_ranges`. Missing compression and
image-format annotations are JSON null, and absent CI8 ranges are an empty list.
Types are exported verbatim, including unknown future formats and JP `bin`
declarations. No decoder or compression is inferred from a name or a comment.
Consumers must reject unsupported schema versions and selected format changes.
Duplicate names, unordered boundaries and ranges without a following boundary
are errors. The final one-element ROM boundary is not an asset.

The exporter describes declared placement, not pixel equivalence, packed-byte
identity or a verified ROM rebuild. Consumers own their selection, UI adaptations
and generated language bindings. Regenerate their metadata when updating the
decomp revision. Use `tools/charmap.txt` for declared glyph mappings; unmapped
glyphs must remain unmapped. Native structures remain in `menu_renderer.h`.

Run `python3 -m unittest discover -s tools -p 'test_asset_layout.py'` for the
ROM-free contract checks. Changes to this schema require an explicit version
decision and updated consumer checks.
