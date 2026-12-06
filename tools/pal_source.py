#!/usr/bin/env python3
"""Inspect shared C definitions when constructing separate PAL source copies.

This helper preserves source spelling. It does not generate code from ROM bytes.
"""

import re


def mask_c(source):
    """Mask comments, literals and directives while retaining source offsets."""
    pattern = re.compile(
        r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|^[ \t]*\#(?:[^\n\\]|\\[^\n]|\\\n)*',
        re.DOTALL | re.MULTILINE,
    )
    return pattern.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), source)


def function_definitions(source):
    """Return (name, declaration start, opening brace, end) for top-level functions."""
    masked = mask_c(source)
    depth = 0
    boundary = 0
    current = None
    result = []
    for i, ch in enumerate(masked):
        if ch == "{":
            if depth == 0:
                prefix = masked[boundary:i]
                signature = re.search(r"\b([A-Za-z_]\w*)\s*\(", prefix)
                if signature and "=" not in prefix and prefix.rstrip().endswith(")"):
                    start = boundary + len(prefix) - len(prefix.lstrip())
                    current = (signature[1], start, i)
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth < 0:
                raise ValueError("unbalanced C braces")
            if depth == 0:
                if current:
                    result.append((*current, i + 1))
                    current = None
                boundary = i + 1
        elif ch == ";" and depth == 0:
            boundary = i + 1
    if depth:
        raise ValueError("unbalanced C braces")
    return result
