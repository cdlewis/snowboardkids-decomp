import unittest

from pal_source import function_definitions


class PalSourceTests(unittest.TestCase):
    def test_preserves_definitions_and_ignores_initializer_braces(self):
        source = """#define OPEN_BRACE { ignored
typedef struct { int member; } Item;
Item items[] = { { 1 } };
void first(void) { const char *s = "} {"; /* } */ }
static int *second(int (*callback)(int)) {
    if (callback(1)) { return 0; }
    return 0;
}
"""
        functions = function_definitions(source)
        self.assertEqual([f[0] for f in functions], ["first", "second"])
        for name, start, opening, end in functions:
            self.assertIn(name, source[start:opening])
            self.assertEqual(source[opening], "{")
            self.assertEqual(source[end - 1], "}")

    def test_prototypes_are_not_definitions(self):
        source = "void declared(void);\nvoid defined(void) { char c = '{'; }\n"
        self.assertEqual([f[0] for f in function_definitions(source)], ["defined"])

    def test_rejects_unbalanced_source(self):
        with self.assertRaisesRegex(ValueError, "unbalanced"):
            function_definitions("void incomplete(void) {")
