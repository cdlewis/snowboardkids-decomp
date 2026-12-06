#!/usr/bin/env python3
"""Export declared top-level ROM ranges without Splat or a ROM."""
import argparse
import json
from pathlib import Path

import yaml

SCHEMA_VERSION = 1
ROOT = Path(__file__).resolve().parents[1]


def export_layout(config, region):
    if region not in ('us', 'jp', 'pal'):
        raise ValueError('region must be us, jp or pal')
    boundaries = []
    names = set()
    for segment in config['segments']:
        if isinstance(segment, dict):
            if 'start' not in segment:
                continue  # BSS-only segments have no ROM range.
            subs = segment.get('subsegments', [])
            if subs and all(isinstance(s, dict) and s.get('type') in ('.bss', 'bss') for s in subs):
                continue
            start = segment['start']
            name = segment.get('name')
            kind = segment['type']
        elif isinstance(segment, list) and segment:
            start = segment[0]
            name = segment[2] if len(segment) > 2 else None
            kind = segment[1] if len(segment) > 1 else None
            segment = {}
        else:
            raise ValueError('invalid top-level segment')
        if not isinstance(start, int) or start < 0:
            raise ValueError('ROM start must be a nonnegative integer')
        name = str(name) if name is not None else f'{start:X}'
        if boundaries and start <= boundaries[-1]['rom_start']:
            raise ValueError('ROM boundaries must increase strictly')
        if kind is not None:
            if name in names:
                raise ValueError(f'duplicate segment name: {name}')
            names.add(name)
        boundaries.append(dict(name=name, type=kind, rom_start=start,
                               compression=segment.get('compression'),
                               image_format=segment.get('image_format'),
                               ci8_entry_ranges=segment.get('ci8_entry_ranges', [])))
    rows = []
    for index, row in enumerate(boundaries):
        if row['type'] is None:
            if index != len(boundaries) - 1:
                raise ValueError('terminal boundary must be last')
            continue
        if index + 1 == len(boundaries):
            raise ValueError(f"missing end boundary for {row['name']}")
        rows.append(dict(row, rom_end=boundaries[index + 1]['rom_start']))
    return dict(schema_version=SCHEMA_VERSION, region=region, segments=rows)


def load_layout(region, root=ROOT):
    suffix = f'.{region}' if region != 'us' else ''
    path = root / f'snowboardkids{suffix}.yaml'
    with path.open() as stream:
        return export_layout(yaml.safe_load(stream), region)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', choices=('us', 'jp', 'pal'), required=True)
    parser.add_argument('--out', type=Path)
    args = parser.parse_args()
    encoded = json.dumps(load_layout(args.version), indent=2) + '\n'
    if args.out:
        args.out.write_text(encoded)
    else:
        print(encoded, end='')


if __name__ == '__main__':
    main()
