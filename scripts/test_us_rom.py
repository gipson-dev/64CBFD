#!/usr/bin/env python3
"""Exercise the direct ROM comparison without any game inputs."""
from contextlib import redirect_stdout
import io
from pathlib import Path
import runpy
import tempfile
import unittest

verifier = runpy.run_path(str(Path(__file__).with_name("verify-us-rom.py")))
check_segments = verifier["check_segments"]


class DirectROM(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.reference = self.root / "reference"
        self.resize(self.reference, 0x4000000)
        (self.root / "assets").mkdir()
        self.fresh = {}
        paths = []
        for name, (start, end) in verifier["US_RANGES"].items():
            if start == 0x42450:
                paths.append("assets/gap.bin")
                self.resize(self.root / paths[-1], start - 0x2D4B0)
            paths.append(name)
            self.fresh[name] = self.root / Path(name).name
            self.resize(self.fresh[name], end - start)
            (self.root / name).write_bytes(b"stale cached segment")
        for i in range(57):
            paths.append(f"assets/{i}.bin")
            self.resize(self.root / paths[-1], 1 if i < 56 else 0x4000000 - end - 56)
        self.layout = self.root / "conker.ld"
        self.layout.write_text("".join(f"build/{p}.o(.data);\n" for p in paths))

    def resize(self, path, size):
        with path.open("wb") as stream:
            stream.truncate(size)

    def check(self):
        with redirect_stdout(io.StringIO()):
            check_segments(self.root, self.reference, self.fresh)

    def test_fresh_inputs_override_stale_cache(self):
        self.check()

    def test_missing_game_input(self):
        del self.fresh["assets/game.us.rzip.bin"]
        with self.assertRaisesRegex(ValueError, "five rebuilt"):
            self.check()

    def test_duplicate_asset(self):
        self.layout.write_text(self.layout.read_text().replace("assets/1.bin", "assets/0.bin"))
        with self.assertRaisesRegex(ValueError, "layout"):
            self.check()

    def test_shifted_boundary_with_identical_bytes(self):
        self.resize(self.fresh["assets/init.us.bin"], 0x2D4B0 - 0x1001)
        self.resize(self.root / "assets/gap.bin", 0x42450 - 0x2D4B0 + 1)
        with self.assertRaisesRegex(ValueError, "boundaries"):
            self.check()

    def test_mutation_after_first_chunk(self):
        with self.fresh["assets/game.us.rzip.bin"].open("r+b") as stream:
            stream.seek(0x100005)
            stream.write(b"x")
        with self.assertRaisesRegex(ValueError, "0x142455"):
            self.check()

    def test_reference_trailer(self):
        self.resize(self.reference, 0x4000001)
        with self.assertRaisesRegex(ValueError, "64 MiB"):
            self.check()


if __name__ == "__main__":
    unittest.main()
