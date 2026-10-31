#ifndef FONT_ENCODING_H
#define FONT_ENCODING_H

/*
 * Build-time conversion for menu text.
 *
 * Source files that include this header may write readable text as:
 *
 *     MenuGlyphScript text[] = { _("{COLOR:2}HELLO WORLD") };
 *
 * tools/textconv.py replaces the _() expression with 16-bit glyph values
 * before the C compiler runs. An END command is appended automatically.
 * Supported directives are documented in tools/charmap.txt.
 * Use _SMALL() for the 8-pixel font: its Japanese glyph indices differ from
 * the 16-pixel font after 0xE5 (tools/charmap.small.txt).
 * Calls may contain adjacent string literals, whitespace, and comments.
 *
 * ASCII_TEXT("Mixed Case") produces "Mixed Case" for US and "MIXED CASE"
 * for JP. It expands to a string literal at build time, with no runtime work.
 * Glyph strings can select translations with _ (US_OR_JP("US", "JP"));
 * the same selector works with _SMALL() and ASCII_TEXT().
 */
#define _(text) 0
#define _FRAGMENT(text) 0
#define _SMALL(text) 0
#define _SMALL_FRAGMENT(text) 0
#define ASCII_TEXT(text) text

#endif
