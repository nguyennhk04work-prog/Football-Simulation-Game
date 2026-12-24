import importlib.util
import tempfile
import unittest
from pathlib import Path
from PIL import Image

MODULE = Path(__file__).parents[1] / "render_player_card_batch.py"
SPEC = importlib.util.spec_from_file_location("batch_card_renderer", MODULE)
RENDERER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(RENDERER)


class BatchCardRendererTests(unittest.TestCase):
    def test_all_ten_layouts_render_portrait_and_preserve_source(self):
        self.assertEqual(len(RENDERER.LAYOUTS), 10)
        palettes = list(RENDERER.PALETTES)
        self.assertGreaterEqual(len(palettes), len(RENDERER.LAYOUTS))
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            source = root / "source.jpg"
            Image.new("RGB", (1600, 1000), (40, 90, 130)).save(source)
            original = source.read_bytes()
            for index, layout in enumerate(RENDERER.LAYOUTS):
                palette = palettes[index]
                output = root / f"{layout}.png"
                RENDERER.render(source, output, {
                    "player_name": "TEST PLAYER",
                    "series_label": "UNASSIGNED SERIES",
                    "layout": layout,
                    "palette": palette,
                    "event_label": "Verified event metadata"
                })
                with Image.open(output) as rendered:
                    self.assertEqual(rendered.size, (1200, 1800))
                    self.assertEqual(rendered.format, "PNG")
            self.assertEqual(source.read_bytes(), original)

    def test_unknown_layout_fails_closed(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            source = root / "source.jpg"
            Image.new("RGB", (100, 100)).save(source)
            with self.assertRaises(ValueError):
                RENDERER.render(source, root / "out.png", {
                    "player_name": "TEST PLAYER", "layout": "invented"
                })

    def test_missing_player_identity_fails_closed(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            source = root / "source.jpg"
            Image.new("RGB", (100, 100)).save(source)
            with self.assertRaises(ValueError):
                RENDERER.render(source, root / "out.png", {"layout": "hero"})


if __name__ == "__main__":
    unittest.main()
