#!/usr/bin/env python3
"""ROM-dependent, complete packed-byte checks for selected US/JP native banks."""
import hashlib
from pathlib import Path
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.asset_layout import load_layout
from tools.course_surface_data_common import load_yaml
from tools.readable_assets import extract_asset, pack_asset
from tools.regional_menu_assets import NAMES


def verify(root=Path(__file__).resolve().parents[1]):
    for region in ('us', 'jp'):
        suffix = '.jp' if region == 'jp' else ''
        config = load_yaml(root / f'snowboardkids{suffix}.yaml')
        rom = (root / f'snowboardkids{suffix}.z64').read_bytes()
        if hashlib.sha1(rom).hexdigest() != config['sha1']:
            raise ValueError(f'{region}: unexpected ROM checksum')
        specs = {s['name']: s for s in config['segments'] if isinstance(s, dict) and 'name' in s}
        rows = {s['name']: s for s in load_layout(region, root)['segments']}
        entries = load_yaml(root / 'tools/menu_asset_entries.yaml')['banks']
        with tempfile.TemporaryDirectory() as directory:
            for name in NAMES:
                row = rows[name]
                original = rom[row['rom_start']:row['rom_end']]
                path = Path(directory) / (name + '.yaml')
                manifest = extract_asset(original, specs[name], path)
                if pack_asset(manifest, path.parent) != original:
                    raise ValueError(f'{region} {name}: packed bytes changed')
                for index, entry in entries.get(name, {}).get('entries', {}).items():
                    if 'width' in entry:
                        actual = manifest['entries'][index]
                        if (actual['width'], actual['height']) != (entry['width'], entry['height']):
                            raise ValueError(f'{region} {name}[{index}]: dimensions differ from metadata')
                print(f'{region} {name}: packed bytes preserved ({len(original)} bytes)')


if __name__ == '__main__':
    verify()
