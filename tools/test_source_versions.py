import unittest

from tools.source_versions import region_source


class SourceVersionTests(unittest.TestCase):
    def test_region_and_elif(self):
        source = "#if defined(VERSION_JP)\njp\n#elif defined(VERSION_US)\nus\n#else\nneither\n#endif\n"
        for region in ("us", "jp"):
            selected = region_source(source, region)
            self.assertEqual(selected.strip(), region)
            self.assertEqual(selected.count("\n"), source.count("\n"))
            self.assertEqual(len(selected), len(source))

    def test_unknown_conditions_and_nested_regions(self):
        source = "#ifdef __clang__\n#if defined(VERSION_JP)\njp\n#else\nus\n#endif\n#else\ncompiler fallback\n#endif\n"
        selected = region_source(source)
        self.assertIn("#ifdef __clang__\n", selected)
        self.assertIn("#else\ncompiler fallback\n#endif\n", selected)
        self.assertIn("us\n", selected)
        self.assertNotIn("jp\n", selected)

    def test_ifndef_and_inactive_nested_else(self):
        source = "#ifndef VERSION_US\n#ifdef FEATURE\njp\n#else\nalso jp\n#endif\n#else\nus\n#endif\n"
        self.assertEqual(region_source(source).strip(), "us")
        self.assertIn("also jp", region_source(source, "jp"))

    def test_pal_guards(self):
        source = "#if defined(VERSION_JP)\njp\n#elif defined(VERSION_PAL)\npal\n#else\nus\n#endif\n"
        for region in ("us", "jp", "pal"):
            self.assertEqual(region_source(source, region).strip(), region)

    def test_rejects_invalid_version(self):
        with self.assertRaises(ValueError):
            region_source("", "invalid")

    def test_compound_guards_preserve_offsets(self):
        source = (
            "#if defined(VERSION_US) || \\\n"
            "    (defined VERSION_PAL && !VERSION_JP) /* western */\n"
            "western\n#elif VERSION_JP\njp\n#else\nother\n#endif\n"
        )
        for region, expected in (("us", "western"), ("pal", "western"), ("jp", "jp")):
            selected = region_source(source, region)
            self.assertEqual(selected.strip(), expected)
            self.assertEqual(len(selected), len(source))
            self.assertEqual(
                [i for i, ch in enumerate(selected) if ch == "\n"],
                [i for i, ch in enumerate(source) if ch == "\n"],
            )

    def test_mixed_conditional_chain_is_kept(self):
        source = (
            "#if VERSION_PAL\npal\n"
            "#elif defined(__clang__) && VERSION_US\nclang\n"
            "#else\nfallback\n#endif\n"
        )
        self.assertEqual(region_source(source, "pal"), source)
        self.assertEqual(region_source(source, "jp"), source)

    def test_ignores_directives_in_comments(self):
        source = "/*\n#if VERSION_PAL\n*/\n#if VERSION_JP\njp\n#endif\n"
        selected = region_source(source, "jp")
        self.assertEqual(selected.splitlines()[:3], source.splitlines()[:3])
        self.assertEqual(selected.splitlines()[4], "jp")


if __name__ == "__main__":
    unittest.main()
