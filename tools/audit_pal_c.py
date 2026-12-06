#!/usr/bin/env python3
"""Audit PAL C reuse against both verified reference builds.

The audit includes IDO local functions recovered from Splat disassembly. It
compares executable instructions independently of trailing alignment NOPs and
reports ambiguous instruction matches as well as established correspondences.
"""

import argparse
import json
import struct
from collections import defaultdict
from pathlib import Path

from match_rom_functions import (
    ROOT,
    function_body,
    match_functions,
    normalized,
    read_region,
)
from mips_object import Elf


def relocation_candidates(root, pal):
    """Compare opcode bits, masking only fields relocated by the reference compiler."""
    candidates = defaultdict(list)
    for region in ("us", "jp"):
        functions, ranges, _, _ = read_region(root, region)
        build = root / ("build/jp" if region == "jp" else "build")
        objects = {}
        groups = defaultdict(lambda: defaultdict(list))
        for function in functions:
            if function.implementation != "c":
                continue
            start = next(
                a
                for a, b, name, _ in ranges
                if name == function.file and a <= function.rom < b
            )
            if function.file not in objects:
                obj = Elf(build / "src" / (function.file + ".o"))
                relocations = {}
                if ".rel.text" in obj.sections:
                    raw = obj.sections[".rel.text"][2]
                    for offset in range(0, len(raw), 8):
                        pc, info = struct.unpack_from(">II", raw, offset)
                        kind = info & 255
                        masks = {2: 0xFFFFFFFF, 4: 0x03FFFFFF, 5: 0xFFFF, 6: 0xFFFF}
                        if kind not in masks:
                            raise ValueError(f"Unsupported MIPS relocation {kind}")
                        relocations[pc] = masks[kind]
                objects[function.file] = obj, relocations
            obj, relocations = objects[function.file]
            body = function_body(function)
            base = function.rom - start
            words = struct.unpack(">" + str(len(body) // 4) + "I", body)
            masks = tuple(relocations.get(base + i * 4, 0) for i in range(len(words)))
            compiled = obj.sections[".text"][2][base : base + len(body)]
            if len(compiled) != len(body):
                raise ValueError(
                    f"Reference object size mismatch: {region}:{function.name}"
                )
            actual = struct.unpack(">" + str(len(words)) + "I", compiled)
            if any(
                (a ^ b) & (~mask & 0xFFFFFFFF)
                for a, b, mask in zip(actual, words, masks)
            ):
                raise ValueError(
                    f"Reference object differs from ROM: {region}:{function.name}"
                )
            key = tuple(word & (~mask & 0xFFFFFFFF) for word, mask in zip(words, masks))
            groups[masks][key].append(function)
        for index, function in enumerate(pal):
            if function.implementation == "c":
                continue
            body = function_body(function)
            words = struct.unpack(">" + str(len(body) // 4) + "I", body)
            for masks, patterns in groups.items():
                if len(masks) != len(words):
                    continue
                key = tuple(
                    word & (~mask & 0xFFFFFFFF) for word, mask in zip(words, masks)
                )
                for reference in patterns.get(key, []):
                    candidates[index].append(
                        {
                            "region": region,
                            "name": reference.name,
                            "source": reference.file,
                            "rom": reference.rom,
                            "size": reference.size,
                            "method": "compiler-relocations",
                        }
                    )
    return candidates


def audit(root):
    pal, _, pal_ram, pal_sha1 = read_region(root, "pal")
    matches_by_pal = defaultdict(list)
    candidates_by_pal = defaultdict(list)
    references = {}
    pal_normalized = [normalized(function_body(f), f.vram, pal_ram)[0] for f in pal]
    for region in ("us", "jp"):
        functions, _, ram, sha1 = read_region(root, region)
        matches, _, methods, conflicts = match_functions(
            functions, pal, ram, pal_ram, allow_padding=True
        )
        references[region] = {
            "sha1": sha1,
            "functions": len(functions),
            "conflicts": len(conflicts),
        }
        normalized_index = defaultdict(list)
        for index, function in enumerate(functions):
            if function.implementation != "c":
                continue  # Handwritten reference assembly has no C to reuse.
            key = normalized(function_body(function), function.vram, ram)[0]
            normalized_index[key].append(function)
            target = matches.get(index)
            if target is not None:
                matches_by_pal[target].append(
                    {
                        "region": region,
                        "name": function.name,
                        "source": function.file,
                        "rom": function.rom,
                        "size": function.size,
                        "method": methods[index],
                        "executable_size": len(function_body(function)),
                    }
                )
        for index, key in enumerate(pal_normalized):
            if pal[index].implementation == "c":
                continue
            for function in normalized_index.get(key, []):
                candidates_by_pal[index].append(
                    {
                        "region": region,
                        "name": function.name,
                        "source": function.file,
                        "rom": function.rom,
                        "size": function.size,
                    }
                )
    relocation_matches = relocation_candidates(root, pal)
    for index, candidates in relocation_matches.items():
        candidates_by_pal[index].extend(candidates)
    rows = []
    for index in sorted(set(matches_by_pal) | set(candidates_by_pal)):
        function = pal[index]
        rows.append(
            {
                "name": function.name,
                "rom": function.rom,
                "size": function.size,
                "source": function.file,
                "implementation": function.implementation,
                "references": matches_by_pal[index],
                "candidates": candidates_by_pal[index],
            }
        )
    pending = [row for row in rows if row["implementation"] != "c"]
    confirmed = [row for row in rows if row["references"]]
    return {
        "schema_version": 1,
        "pal_sha1": pal_sha1,
        "references": references,
        "summary": {
            "confirmed_matches": len(confirmed),
            "confirmed_using_c": sum(row["implementation"] == "c" for row in confirmed),
            "pending_compiler_relocation_candidates": len(relocation_matches),
            "pending_confirmed": sum(bool(row["references"]) for row in pending),
            "pending_instruction_candidates": sum(
                not row["references"] for row in pending
            ),
            "total_pal_functions": len(pal),
            "total_pal_c_functions": sum(f.implementation == "c" for f in pal),
        },
        "functions": rows,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    report = audit(args.root)
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report["summary"], indent=2))
    for row in report["functions"]:
        if row["implementation"] == "c":
            continue
        references = row["references"] or row["candidates"]
        identities = ", ".join(
            sorted({f"{r['region']}:{r['source']}:{r['name']}" for r in references})
        )
        print(f"ASM 0x{row['rom']:X} {row['name']}: {identities}")
    return bool(
        report["summary"]["pending_confirmed"]
        or report["summary"]["pending_instruction_candidates"]
    )


if __name__ == "__main__":
    raise SystemExit(main())
