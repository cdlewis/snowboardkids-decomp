import unittest

from asset_layout import export_layout, load_layout


class AssetLayoutTests(unittest.TestCase):
    def test_selected_regional_ranges_and_formats(self):
        names = ('_2427D0', 'MENU_FONT_WIDE', 'MENU_FONT_NARROW', '_59AAA0', 'MENU_LOGO_BACKGROUND', '_5A1ED0', '_60F1A0')
        starts = {
            'us': (0x2427D0, 0x593D10, 0x598A70, 0x59AAA0, 0x59DFE0, 0x5A1ED0, 0x60F1A0),
            'jp': (0x242530, 0x588340, 0x58D060, 0x58F090, 0x592890, 0x596920, 0x603DD0),
        }
        ends = {
            'us': (0x243270, 0x598A70, 0x59AAA0, 0x59DFE0, 0x59E7F0, 0x5C5320, 0x60F990),
            'jp': (0x243040, 0x58D060, 0x58F090, 0x592890, 0x593240, 0x5BA090, 0x604650),
        }
        for region in starts:
            result = load_layout(region)
            self.assertEqual(result['schema_version'], 1)
            self.assertEqual(result['region'], region)
            rows = {row['name']: row for row in result['segments']}
            for name, start, end in zip(names, starts[region], ends[region]):
                with self.subTest(region=region, name=name):
                    self.assertEqual((rows[name]['rom_start'], rows[name]['rom_end']), (start, end))
                    self.assertEqual(rows[name]['type'], 'tilemap' if name == 'MENU_LOGO_BACKGROUND' else 'sprite_table')
                    self.assertIsNone(rows[name]['compression'])
            self.assertEqual(rows['_59AAA0']['ci8_entry_ranges'], [[55, 67]])
            self.assertEqual(rows['_5A1ED0']['ci8_entry_ranges'], [[59, 395]])
            self.assertEqual(rows['MENU_LOGO_BACKGROUND']['image_format'], 'ci4')

    def test_bss_only_segments_do_not_own_rom_bytes(self):
        config = dict(segments=[dict(start=0, type='code', name='buffers',
                                    subsegments=[dict(type='.bss', name='buffer')]),
                                [0, 'bin', 'asset'], [16]])
        self.assertEqual([s['name'] for s in export_layout(config, 'us')['segments']], ['asset'])

    def test_contract_and_terminal_boundary(self):
        config = dict(segments=[dict(start=16, name='font', type='future_format', compression='none'), [32]])
        self.assertEqual(export_layout(config, 'us'), dict(schema_version=1, region='us', segments=[
            dict(name='font', type='future_format', rom_start=16, rom_end=32,
                 compression='none', image_format=None, ci8_entry_ranges=[])]))

    def test_invalid_layouts_are_rejected(self):
        cases = [
            ([[0, 'bin', 'a'], [16, 'bin', 'a'], [32]], 'duplicate'),
            ([[0, 'bin', 'a']], 'missing end'),
            ([[0], [16, 'bin']], 'terminal'),
            ([[16, 'bin'], [0]], 'increase'),
            ([[0, 'bin'], [0]], 'increase'),
        ]
        for segments, error in cases:
            with self.subTest(segments=segments), self.assertRaisesRegex(ValueError, error):
                export_layout(dict(segments=segments), 'us')


if __name__ == '__main__':
    unittest.main()
