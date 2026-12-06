#!/usr/bin/env python3

import unittest
from pathlib import Path

import textconv


class TextConverterTests(unittest.TestCase):
    def setUp(self):
        self.characters, self.named_values = textconv.parse_charmap(Path(__file__).with_name("charmap.txt"))

    def test_pal_uses_non_japanese_text(self):
        source = '#include "font_encoding.h"\nint x = US_OR_JP(1, 2); const u16 text[] = _(US_OR_JP("HELLO", "WORLD"));'
        self.assertEqual(
            textconv.process_source(source, self.characters, self.named_values, version="pal"),
            textconv.process_source(source, self.characters, self.named_values, version="us"),
        )

    def test_encodes_glyphs_controls_and_terminator(self):
        values = textconv.encode_text(
            "{COLOR:2}A 9{END}{CREDITS_MANAGER_LEFT}Z{CREDITS_MANAGER_RIGHT}",
            self.characters,
            self.named_values,
        )
        self.assertEqual(values, [0xFFFC, 2, 0xA, 0xFFFE, 9, 0xFFFF, 0xF8, 0x23, 0xF9, 0xFFFF])

    def test_supports_newline_null_and_named_controls(self):
        values = textconv.encode_text(
            r"A\nB\0{PAGE_BREAK}{TITLE_LEFT}C{TITLE_RIGHT}",
            self.characters,
            self.named_values,
        )
        self.assertEqual(values, [0xA, 0xFFFD, 0xB, 0xFFFF, 0xFFFB, 0xF5, 0xC, 0xF6, 0xFFFF])

    def test_encodes_menu_punctuation(self):
        values = textconv.encode_text("IT'S: OK, YES!? -/\"", self.characters, self.named_values)
        self.assertEqual(
            values,
            [0x12, 0x1D, 0x27, 0x1C, 0x2E, 0xFFFE, 0x18, 0x14, 0x2A,
             0xFFFE, 0x22, 0xE, 0x1C, 0x24, 0x30, 0xFFFE, 0x2B, 0x2D,
             0x25, 0xFFFF],
        )

    def test_verified_settings_punctuation_round_trip(self):
        values = textconv.encode_text('+=@', self.characters, self.named_values)
        self.assertEqual(values, [0x29, 0x2F, 0x31, 0xFFFF])
        decoded = textconv.decode_text(values, self.characters, self.named_values)
        self.assertEqual(textconv.encode_text(decoded, self.characters, self.named_values, append_terminator=False), values)

    def test_all_opted_in_source_text_is_encodable(self):
        source_root = Path(__file__).resolve().parents[1] / "src"
        for path in source_root.rglob("*.c"):
            source = path.read_text()
            if '"font_encoding.h"' not in source:
                continue
            with self.subTest(path=path.relative_to(source_root)):
                textconv.process_source(source, self.characters, self.named_values)
                self.assertNotRegex(source, r"\{0x[0-9A-Fa-f]+\}")

    def test_converts_only_opted_in_sources(self):
        plain = 'u16 text[] = { _("A") };\n'
        self.assertEqual(textconv.process_source(plain, self.characters, self.named_values), plain)

        opted_in = '#include "font_encoding.h"\nu16 text[] = { _("A") };\n'
        self.assertEqual(
            textconv.process_source(opted_in, self.characters, self.named_values),
            '#include "font_encoding.h"\nu16 text[] = { 0x000A, 0xFFFF };\n',
        )

    def test_converts_unterminated_fragment(self):
        source = '#include "font_encoding.h"\nu16 text[] = { _FRAGMENT("AB") };\n'
        self.assertEqual(
            textconv.process_source(source, self.characters, self.named_values),
            '#include "font_encoding.h"\nu16 text[] = { 0x000A, 0x000B };\n',
        )

    def test_accepts_wrapped_calls_and_adjacent_literals(self):
        source = '#include "font_encoding.h"\nu16 text[] = { _ (\n "HELLO "\n "WORLD"\n ) };\n'
        converted = textconv.process_source(source, self.characters, self.named_values)
        self.assertNotIn('_ (', converted)
        self.assertEqual(converted.count("\n"), source.count("\n"))
        expected = textconv.encode_text("HELLO WORLD", self.characters, self.named_values)
        self.assertIn(", ".join(f"0x{value:04X}" for value in expected), converted)

    def test_accepts_comments_between_macro_tokens(self):
        source = '#include "font_encoding.h"\nu16 text[] = { _ /* call */ ( /* a */ "A" // b\n "B" /* end */ ) };'
        converted = textconv.process_source(source, self.characters, self.named_values)
        self.assertIn('0x000A, 0x000B, 0xFFFF', converted)
        self.assertEqual(converted.count("\n"), source.count("\n"))

    def test_does_not_convert_macro_spelling_in_literals(self):
        source = '#include "font_encoding.h"\nconst char *s = "_(\\\"BAD\\\") // /*";\nchar c = \'_\';\nu16 t[] = { _("A") };'
        converted = textconv.process_source(source, self.characters, self.named_values)
        self.assertIn('"_(\\\"BAD\\\") // /*"', converted)
        self.assertIn("char c = '_';", converted)
        self.assertIn('0x000A, 0xFFFF', converted)

    def test_fragment_supports_adjacent_literals_without_terminator(self):
        source = '#include "font_encoding.h"\nu16 t[] = { _FRAGMENT ( "A" "B" ) };'
        self.assertIn('{ 0x000A, 0x000B }', textconv.process_source(source, self.characters, self.named_values))

    def test_rejects_nonliteral_macro_arguments(self):
        for argument in ('', 'text', '"A", "B"', '"A" + "B"'):
            with self.subTest(argument=argument), self.assertRaises(textconv.TextConversionError):
                textconv.process_source('#include "font_encoding.h"\nu16 t[] = { _(' + argument + ') };',
                                        self.characters, self.named_values)

    def test_japanese_glyphs_match_font_indices(self):
        self.assertEqual(textconv.encode_text("{COLOR:7}ボードを選択。", self.characters, self.named_values),
                         [0xFFFC, 7, 0x7F, 0x2B, 0x7A, 0x8E, 0xD5, 0xD6, 0x32, 0xFFFF])

    def test_small_font_uses_its_own_kanji_and_punctuation(self):
        source = '#include "font_encoding.h"\nu16 a[] = { _("回、") };\nu16 b[] = { _SMALL ( "回" "、" ) };'
        converted = textconv.process_source(source, self.characters, self.named_values)
        self.assertIn('a[] = { 0x0107, 0x00F3, 0xFFFF }', converted)
        self.assertIn('b[] = { 0x0118, 0x0114, 0xFFFF }', converted)

    def test_small_font_fragment_omits_terminator(self):
        source = '#include "font_encoding.h"\nu16 t[] = { _SMALL_FRAGMENT("曲") };'
        self.assertIn('{ 0x00FF }', textconv.process_source(source, self.characters, self.named_values))

    def test_small_font_round_trip_and_coverage(self):
        characters, named_values = textconv.parse_charmap(Path(__file__).with_name("charmap.small.txt"))
        values = list(range(0x119)) + [0xFFFC, 7, 0xFFFD, 0xFFFE, 0xFFFF]
        self.assertFalse(set(range(0x119)) - set(characters.values()) - set(named_values.values()))
        self.assertEqual(textconv.encode_text(textconv.decode_text(values, characters, named_values),
                                             characters, named_values, False), values)

    def test_ascii_text_changes_case_only_for_jp(self):
        source = '#include "font_encoding.h"\nconst char *s = ASCII_TEXT("  -Make Bonus- 50G");\n'
        us = textconv.process_source(source, self.characters, self.named_values, version="us")
        jp = textconv.process_source(source, self.characters, self.named_values, version="jp")
        self.assertIn('"  -Make Bonus- 50G"', us)
        self.assertIn('"  -MAKE BONUS- 50G"', jp)
        self.assertNotIn('ASCII_TEXT(', us + jp)

    def test_ascii_text_accepts_wrapping_and_preserves_escape_values(self):
        source = '#include "font_encoding.h"\nconst char *s = ASCII_TEXT (\n "Lap\\n" /* split */ "Time\\t\\\"Ok\\\""\n );\n'
        converted = textconv.process_source(source, self.characters, self.named_values, version="jp")
        self.assertIn(r'"LAP\nTIME\t\"OK\""', converted)
        self.assertEqual(converted.count("\n"), source.count("\n"))

    def test_ascii_text_decodes_numeric_escapes_per_literal(self):
        source = '#include "font_encoding.h"\nconst char *s = ASCII_TEXT("\\x61\\141z" "\\x6" "1" "\\0007\\200");'
        us = textconv.process_source(source, self.characters, self.named_values, version="us")
        jp = textconv.process_source(source, self.characters, self.named_values, version="jp")
        self.assertIn(r'"aaz\0061\0007\200"', us)
        self.assertIn(r'"AAZ\0061\0007\200"', jp)

    def test_ascii_text_ignores_macro_names_in_comments_and_strings(self):
        source = '#include "font_encoding.h"\n// ASCII_TEXT("Comment")\nconst char *s = "ASCII_TEXT(\\\"Literal\\\")";'
        self.assertEqual(textconv.process_source(source, self.characters, self.named_values, version="jp"), source)

    def test_ascii_text_rejects_invalid_escapes_and_non_ascii_input(self):
        for text in (r'\q', r'\x', r'\x100', '雪'):
            with self.subTest(text=text), self.assertRaises(textconv.TextConversionError):
                textconv.process_source('#include "font_encoding.h"\nconst char *s = ASCII_TEXT("' + text + '");',
                                        self.characters, self.named_values, version="jp")

    def test_us_or_jp_selects_text_before_glyph_encoding(self):
        source = '#include "font_encoding.h"\nu16 t[] = { _(US_OR_JP("A", "あ")) };'
        self.assertIn('{ 0x000A, 0xFFFF }', textconv.process_source(source, self.characters, self.named_values))
        self.assertIn('{ 0x0090, 0xFFFF }', textconv.process_source(source, self.characters, self.named_values, version="jp"))

    def test_us_or_jp_supports_wrapping_comments_and_adjacent_text(self):
        source = '#include "font_encoding.h"\nu16 t[] = { _("A" US_OR_JP( /* US */ "B",\n /* JP */ "C" "D") "E") };'
        us = textconv.process_source(source, self.characters, self.named_values)
        jp = textconv.process_source(source, self.characters, self.named_values, version="jp")
        self.assertIn('0x000A, 0x000B, 0x000E, 0xFFFF', us)
        self.assertIn('0x000A, 0x000C, 0x000D, 0x000E, 0xFFFF', jp)
        self.assertEqual(us.count("\n"), source.count("\n"))

    def test_us_or_jp_rejects_invalid_selected_text_arguments(self):
        for arguments in ('"A"', ', "B"', '"A", "B", "C"'):
            with self.subTest(arguments=arguments), self.assertRaises(textconv.TextConversionError):
                textconv.process_source('#include "font_encoding.h"\nu16 t[] = { _(US_OR_JP(' + arguments + ')) };',
                                        self.characters, self.named_values)
        source = '#include "font_encoding.h"\nu16 t[] = { _(US_OR_JP("A", variable)) };'
        self.assertIn('0x000A', textconv.process_source(source, self.characters, self.named_values))
        with self.assertRaises(textconv.TextConversionError):
            textconv.process_source(source, self.characters, self.named_values, version="jp")

    def test_us_or_jp_handles_c_statements_without_a_glyph_header(self):
        source = 'US_OR_JP(\n { f(1, 2);\n g(3); },\n {}\n);\n'
        us = textconv.process_source(source, self.characters, self.named_values)
        jp = textconv.process_source(source, self.characters, self.named_values, version="jp")
        self.assertIn('f(1, 2);\n g(3);', us)
        self.assertNotIn('f(', jp)
        self.assertEqual(us.count("\n"), source.count("\n"))
        self.assertEqual(jp.count("\n"), source.count("\n"))

    def test_us_or_jp_handles_nested_selection_and_empty_arguments(self):
        source = 'US_OR_JP(US_OR_JP(1, 2), 3) + US_OR_JP(, 4)'
        self.assertEqual(textconv.process_source(source, self.characters, self.named_values).strip(), '1 +')
        self.assertEqual(textconv.process_source(source, self.characters, self.named_values, version="jp").strip(), '3 +  4')

    def test_menu_font_has_no_unmapped_glyphs(self):
        mapped = set(self.characters.values()) | set(self.named_values.values())
        self.assertEqual(set(range(0x12E)) - mapped, set())

    def test_decode_reencodes_all_font_glyphs_and_controls(self):
        values = list(range(0x12E)) + [0xFFFC, 7, 0xFFFD, 0xFFFE, 0xFFFF]
        decoded = textconv.decode_text(values, self.characters, self.named_values)
        self.assertEqual(textconv.encode_text(decoded, self.characters, self.named_values, False), values)

    def test_ignores_macro_syntax_in_comments(self):
        source = '#include "font_encoding.h"\n// _("BAD")\nu16 text[] = { _("A") };\n'
        converted = textconv.process_source(source, self.characters, self.named_values)
        self.assertIn('// _("BAD")', converted)
        self.assertIn("{ 0x000A, 0xFFFF }", converted)

    def test_rejects_unknown_directive_character_and_color(self):
        for source in ("{NOPE}", "a", "{COLOR:65536}"):
            with self.subTest(source=source):
                with self.assertRaises(textconv.TextConversionError):
                    textconv.encode_text(source, self.characters, self.named_values)


if __name__ == "__main__":
    unittest.main()
