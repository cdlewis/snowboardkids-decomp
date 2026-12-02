import hashlib
from pathlib import Path
import tempfile
import unittest

from tools.course_surface_data_common import write_yaml
from tools.course_sprite_table_common import parse_course_sprite_table
from tools.regional_menu_assets import prepare


class RegionalMenuAssetTests(unittest.TestCase):
    def fixture(self, root):
        # Empty sprite table: enough to exercise ownership and exact repacking.
        blob = bytes(8)
        (root / 'snowboardkids.jp.z64').write_bytes(blob)
        write_yaml(root / 'snowboardkids.jp.yaml', dict(sha1=hashlib.sha1(blob).hexdigest(), segments=[
            dict(name='_2427D0', start=0, type='sprite_table'), [8]]))
        stage = root / 'build/jp/asset-staging/readable/_2427D0.yaml'
        write_yaml(stage, dict(schema_version=2, name='_2427D0', format='sprite_table', compression='none',
                              decompressed_size=8, **parse_course_sprite_table(blob)))
        return stage

    def test_jp_install_is_isolated_and_preserves_existing_edits(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.fixture(root)
            us = root / 'assets/sprites/font/asset.yaml'
            us.parent.mkdir(parents=True)
            us.write_text('US edited bundle')
            prepare(root)
            target = root / 'assets.jp/readable/_2427D0.yaml'
            self.assertTrue(target.exists())
            target.write_text('JP edited manifest')
            prepare(root)
            self.assertEqual(target.read_text(), 'JP edited manifest')
            self.assertEqual(us.read_text(), 'US edited bundle')

    def test_failed_byte_check_does_not_install(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            stage = self.fixture(root)
            stage.write_text(stage.read_text().replace('unknown_0: 0', 'unknown_0: 1'))
            with self.assertRaisesRegex(ValueError, 'packed bytes'):
                prepare(root)
            self.assertFalse((root / 'assets.jp').exists())
