"""Exercise frame layer 22 from its caller and require the unguarded IDO slot."""

import subprocess
import unittest

from verify_ido_slots import GAME, check_compiler

from tools.tests import test_game_frame_layer_22 as layer
from tools.tests.test_game_random_dispatch import START, native_command


class FrameLayer22DirectTests(layer.FrameLayer22Tests):
    def test_compiler(self):
        check_compiler(
            {"build/src/game/generated_11FF10.c.o": [("func_150F2A60", 556, 35)]}
        )

    def test_second_record_required(self):
        # A first-record miss must still allow the second record to trigger a reset.
        src = (GAME / "src/game/generated_11FF10.c").read_text()
        begin = src.rindex("typedef struct {", 0, src.index("} FrameLayerRecord2A60;"))
        body = src[begin : src.index("void func_150F2C8C(")]
        self.assertEqual(body.count("func_151149AC(250 - i)"), 2)
        broken = body.replace("func_151149AC(250 - i)", "func_151149AC(250)")
        path = self.path / "repeated-id.c"
        binary = path.with_suffix("")
        path.write_text(
            "#include <ultra64.h>\nstruct struct127;\nextern u8 D_800CC2D0[];\n"
            + broken
            + layer.DRIVER
            + "static int run(void) {\n"
            + layer.CASES
            + "\nreturn 0;\n}\n"
            + START
        )
        for opt in ("-O0", "-O2"):
            subprocess.run(
                [*native_command(opt), "-mstackrealign", path, "-o", binary],
                cwd=GAME.parent,
                check=True,
            )
            self.assertEqual(subprocess.run([binary], timeout=5).returncode, 22, opt)


if __name__ == "__main__":
    unittest.main(verbosity=2)
