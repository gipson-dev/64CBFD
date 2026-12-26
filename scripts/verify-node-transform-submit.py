"""Verify node transform submission with the literal retail stack layout."""
from pathlib import Path
import re
import runpy
import struct
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_node_transform_submit_match as node


class DirectChecks(node.GameNodeTransformSubmitMatchTests):
    def compare(self, memory, forms=None, **settings):
        # The original test mapped the compiler's terminator at SP+0x3E.
        # All builds must now pass its literal retail address at SP+0x40.
        expected = node.reference(memory, marker=0x40, **settings)
        models = []
        for code in forms or (self.original, self.fitted):
            model = node.SubmitOracle(code, memory, **settings).run()
            self.assertEqual((model.memory, model.events, model.calls), expected)
            models.append(model)
        return models

    def receipt(self, name, **values):
        print(name, values["cases"], "paired cases")
        if name == "aliases":
            print(values["fired_retail_fitted_fault_pairs"], "paired fault prefixes")


def native(checks):
    text = (GAME / "src/game/generated_6C960.c").read_text()
    body = re.search(r"^void func_1503F4B0\(u8 \*node\) \{.*?^}", text, re.M | re.S).group()

    def run(label, variant, opt):
        return checks.run_native(label, node.NATIVE_PREFIX + variant + node.NATIVE_RUNNER, opt)

    for opt in ("-O0", "-O2", "-O3"):
        assert run("submit" + opt, body, opt) == (0, "")
    controls = {
        "size": body.replace("0x320, 1", "0x300, 1"),
        "flag": body.replace("[0x3F6] = 1", "[0x3F6] = 0"),
        "cursor": body.replace("func_150A9984(((u8 **)(node + 0x3E8))[D_800BE9C0],",
                               "func_150A9984(buffer,"),
        "count": body.replace("        submissionCount = node[0x3F4];", "").replace(
            "        func_150A81D0(", "        submissionCount = node[0x3F4];\n        func_150A81D0("),
    }
    for label, variant in controls.items():
        assert variant != body
        status, _ = run(label, variant, "-O2")
        assert status > 0, label
    print("7680 native cases per profile, four negative controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_6C960.c.o": [("func_1503F4B0", 264, 14)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    checks = DirectChecks()
    checks.rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (checks.rom[0x2D4B0:0x2275E0], checks.rom[0x2275E0:0x255880])
    checks.original = list(struct.unpack_from(">66I", checks.rom, 0x6C960))
    checks.fitted = list(struct.unpack_from(">66I", text, 0x3F4B0))
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        checks.out = Path(tmp)
        native(checks)
    checks.test_02_all_selector_count_bytes_gates_NULL_temporary_and_float_bits()
    checks.test_03_live_mutations_aliases_and_fired_fault_pairs()
    checks.test_10_three_retail_JAL_delay_slot_windows()
