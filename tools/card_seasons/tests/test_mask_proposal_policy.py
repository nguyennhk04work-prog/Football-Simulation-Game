import importlib.util
import unittest
from pathlib import Path

MODULE = Path(__file__).parents[1] / "propose_artwork_mask.py"
SPEC = importlib.util.spec_from_file_location("propose_artwork_mask", MODULE)
PROPOSER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(PROPOSER)


class MaskProposalPolicyTests(unittest.TestCase):
    def test_only_local_models_are_allowlisted(self):
        self.assertIn("u2net_human_seg", PROPOSER.ALLOWED_MODELS)
        self.assertNotIn("withoutbg", PROPOSER.ALLOWED_MODELS)
        self.assertNotIn("cloud", PROPOSER.ALLOWED_MODELS)

    def test_model_allowlist_is_explicit(self):
        self.assertEqual(
            PROPOSER.ALLOWED_MODELS,
            {"u2net_human_seg", "u2net", "u2netp", "isnet-general-use"}
        )


if __name__ == "__main__":
    unittest.main()
