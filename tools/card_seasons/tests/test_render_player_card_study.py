import importlib.util
import tempfile
import unittest
from pathlib import Path
from PIL import Image

MODULE = Path(__file__).parents[1] / "render_player_card_study.py"
SPEC = importlib.util.spec_from_file_location("card_study_renderer", MODULE)
RENDERER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(RENDERER)


class MessiCardStudyTests(unittest.TestCase):
    def test_focus_crop_renders_portrait_without_mutating_master(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp)
            source=root/"master.jpg"
            output=root/"study.png"
            Image.new("RGB",(3200,2000),(80,40,20)).save(source)
            before=source.read_bytes()
            RENDERER.render(source,output,{
                "player_name":"LIONEL MESSI",
                "focus_box":[0.22,0.0,1.0,1.0],
                "artwork_height":900
            })
            with Image.open(output) as image:
                self.assertEqual(image.size,(1200,1800))
                self.assertEqual(image.format,"PNG")
            self.assertEqual(source.read_bytes(),before)

    def test_invalid_focus_box_fails_closed(self):
        with self.assertRaises(ValueError):
            RENDERER.crop_focus(Image.new("RGB",(100,100)),[0.8,0,0.2,1],(100,100))


if __name__=="__main__":
    unittest.main()
