"""Select regional C source for inspection tools without expanding C macros."""

import ast
import re
from pathlib import Path

REGION = r"VERSION_(?:US|JP|PAL)"
DEFINED = re.compile(rf"\bdefined\s*(?:\(\s*({REGION})\s*\)|\s+({REGION})\b)")
DIRECTIVE = re.compile(
    r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b([^\n]*(?:(?<=\\)\n[^\n]*)*)",
    re.MULTILINE,
)


def _condition(op, expression, version):
    """Evaluate a condition made up only of region macros and Boolean operators."""
    expression = re.sub(
        r"/\*.*?\*/|//.*", " ", expression.replace("\\\n", " "), flags=re.DOTALL
    )
    selected = "VERSION_" + version.upper()
    if op in ("ifdef", "ifndef"):
        name = expression.strip()
        if not re.fullmatch(REGION, name):
            return None
        return (name == selected) if op == "ifdef" else (name != selected)

    expression = DEFINED.sub(lambda m: str((m[1] or m[2]) == selected), expression)
    expression = re.sub(rf"\b{REGION}\b", lambda m: str(m[0] == selected), expression)
    if not re.fullmatch(r"(?:True|False|&&|\|\||[!()\s])*", expression):
        return None
    expression = (
        expression.replace("&&", " and ").replace("||", " or ").replace("!", " not ")
    )

    def evaluate(node):
        if isinstance(node, ast.Constant) and isinstance(node.value, bool):
            return node.value
        if isinstance(node, ast.UnaryOp) and isinstance(node.op, ast.Not):
            return not evaluate(node.operand)
        if isinstance(node, ast.BoolOp):
            values = [evaluate(value) for value in node.values]
            return all(values) if isinstance(node.op, ast.And) else any(values)
        raise ValueError("unsupported regional condition")

    try:
        return evaluate(ast.parse(expression.strip(), mode="eval").body)
    except (SyntaxError, ValueError):
        return None


def region_source(source, version="us"):
    """Resolve VERSION_US/JP/PAL guards, retaining other preprocessor directives.

    Mask excluded characters instead of removing them so source offsets stay valid.
    This is for source inspection; compilation still uses the C preprocessor.
    """
    if version not in ("us", "jp", "pal"):
        raise ValueError("version must be us, jp or pal")

    def mask(text):
        return re.sub(r"[^\n]", " ", text)

    # Mask comments for directive discovery while keeping their original offsets.
    scan = re.sub(
        r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
        lambda m: mask(m[0]) if m[0].startswith(("//", "/*")) else m[0],
        source,
        flags=re.DOTALL,
    )
    directives = list(DIRECTIVE.finditer(scan))
    conditions = {}
    regional_groups = {}
    stack = []
    # Preserve a whole conditional chain if any branch depends on other macros.
    for directive in directives:
        op, expression = directive.groups()
        start = directive.start()
        if op in ("if", "ifdef", "ifndef", "elif"):
            conditions[start] = _condition(op, expression, version)
        if op in ("if", "ifdef", "ifndef"):
            stack.append(start)
            regional_groups[start] = conditions[start] is not None
        elif op == "elif" and stack and conditions[start] is None:
            regional_groups[stack[-1]] = False
        elif op == "endif" and stack:
            stack.pop()
    if stack:
        raise ValueError("unclosed source conditional")

    output = []
    active = True
    cursor = 0
    for directive in directives:
        start, end = directive.span()
        output.append(source[cursor:start] if active else mask(source[cursor:start]))
        op = directive[1]
        emit = active
        if op in ("if", "ifdef", "ifndef"):
            regional = regional_groups[start]
            chosen = conditions[start]
            stack.append((regional, active, chosen))
            if regional:
                emit = False
                active = active and chosen
        elif op in ("elif", "else") and stack and stack[-1][0]:
            regional, parent, chosen = stack[-1]
            condition = op == "else" or conditions[start]
            emit = False
            active = parent and not chosen and condition
            stack[-1] = (regional, parent, chosen or condition)
        elif op == "endif" and stack:
            regional, active, _ = stack.pop()
            emit = active and not regional
        output.append(source[start:end] if emit else mask(source[start:end]))
        cursor = end
    output.append(source[cursor:] if active else mask(source[cursor:]))
    return "".join(output)


def read_source(path, version="us"):
    return region_source(Path(path).read_text(), version)
