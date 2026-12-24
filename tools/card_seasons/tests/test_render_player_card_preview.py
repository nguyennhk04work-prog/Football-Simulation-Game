import importlib.util
import tempfile
import unittest
from pathlib import Path

from PIL import Image

MODULE = Path(__file__).parents[1] / "render_player_card_preview.py"
SPEC = importlib.util.spec_from_file_location("card_preview_renderer", MODULE)
RENDERER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(RENDERER)


class PlayerCardPreviewTests(unittest.TestCase):
    def test_renderer_outputs_portrait_card_and_preserves_source_file(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            artwork = root / "group.jpg"
            output = root / "preview.png"
            Image.new("RGB", (1600, 1000), (40, 80, 120)).save(artwork)
            before = artwork.read_bytes()
            RENDERER.render_card(artwork, output, {
                "player_name": "LIONEL MESSI",
                "series_label": "MOMENT EDITION",
                "club_label": "FC BARCELONA",
                "event_label": "Barcelona 3-1 Atletico Madrid",
                "date_label": "11 JANUARY 2015",
            })
            with Image.open(output) as rendered:
                self.assertEqual(rendered.size, (1200, 1800))
                self.assertEqual(rendered.format, "PNG")
            self.assertEqual(artwork.read_bytes(), before)


if __name__ == "__main__":
    unittest.main()
