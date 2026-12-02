#!/usr/bin/env python3
"""Prepare and pack isolated JP menu assets using the native Python codecs."""
import argparse
import hashlib
from pathlib import Path
import shutil
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.course_surface_data_common import load_yaml
from tools.asset_parts import write_dependencies
from tools.readable_assets import pack_asset

ROOT = Path(__file__).resolve().parents[1]
NAMES = ('_2427D0', 'MENU_FONT_WIDE', 'MENU_FONT_NARROW', '_59AAA0',
         'MENU_LOGO_BACKGROUND', '_5A1ED0', '_60F1A0')


def prepare(root=ROOT):
    config = load_yaml(root / 'snowboardkids.jp.yaml')
    rom = (root / 'snowboardkids.jp.z64').read_bytes()
    if hashlib.sha1(rom).hexdigest() != config['sha1']:
        raise ValueError('JP ROM checksum differs from configuration')
    segments = config['segments']
    for index, spec in enumerate(segments):
        if not isinstance(spec, dict) or spec.get('name') not in NAMES:
            continue
        following = segments[index + 1]
        end = following['start'] if isinstance(following, dict) else following[0]
        source = root / 'build/jp/asset-staging/readable' / (spec['name'] + '.yaml')
        original = rom[spec['start']:end]
        if pack_asset(load_yaml(source), source.parent) != original:
            raise ValueError(f"{spec['name']}: JP extraction changed packed bytes")
        target = root / 'assets.jp/readable' / source.name
        if not target.exists():
            target.parent.mkdir(parents=True, exist_ok=True)
            # Image paths are bank-scoped, so copying this bank cannot touch US
            # files or another JP bank. Existing manifests own their edited images.
            images = source.parent / spec['name']
            destination = target.parent / spec['name']
            if destination.exists():
                raise ValueError(f'{destination}: orphan image tree; preserve it before extraction')
            if images.exists():
                shutil.copytree(images, destination)
            shutil.copy2(source, target)
        print(f"{spec['name']}: original JP packed SHA256 {hashlib.sha256(original).hexdigest()}")


def pack(source, output):
    output.parent.mkdir(parents=True, exist_ok=True)
    manifest = load_yaml(source)
    output.write_bytes(pack_asset(manifest, source.parent))
    write_dependencies(source, manifest, output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='command', required=True)
    sub.add_parser('prepare')
    command = sub.add_parser('pack')
    command.add_argument('source', type=Path)
    command.add_argument('output', type=Path)
    args = parser.parse_args()
    if args.command == 'prepare':
        prepare()
    else:
        pack(args.source, args.output)
