#!/usr/bin/env python3
"""Check the main resource loader against the retail slot, guest model and native harness."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_main_resource_loader as loader

GAME = ROOT / "conker"
ENTRY = 0x1503CF20
NAME = "func_1503CF20"
SOURCE = "src/game/generated_6A3D0.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 1096)
    for offset in (0x5B0BC, 0x6AFA4):
        call = linked(0x15000000 + offset - 0x2D4B0, 8)
        assert struct.unpack_from(">I", call)[0] == 0x0D40F3C8
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    target = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-n", "-W", SOURCE, target], cwd=GAME, text=True)
    selected = target + ".loader.compact"
    assert f"--function-object {NAME}={selected}" in plan
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        def compile_profile(output):
            cmd, = [shlex.split(line) for line in plan.splitlines()
                    if "/cc -c " in line and f" -o {output} " in line]
            assert ("-Wo,-noprecolor" in cmd) == (output == selected)
            assert cmd[-2:] == [output, SOURCE]
            obj = Path(temp).relative_to(GAME) / Path(output).name
            subprocess.run([*cmd[:-2], obj, SOURCE], cwd=GAME, check=True)
            return payload(GAME / obj, NAME)

        primary, primary_refs = compile_profile(target + ".compact")
        raw, refs = compile_profile(selected)

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == 1096 and refs == bindings and len(refs) == 47
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff88")
    changes = {i for i in range(0, len(raw), 4) if raw[i:i+4] != fitted[i:i+4]}
    assert len(primary) == len(raw) and primary_refs == refs
    assert {i for i in range(0, len(raw), 4) if primary[i:i+4] != fitted[i:i+4]} == {
        0x3BC, 0x3C0, 0x3CC, 0x3E4, 0x3E8, 0x3F4}
    assert struct.unpack_from(">2I", raw, 44 * 4) == (0x100000DB, 0x24020001)
    # Only the first cleanup call still needs a v0 to a0 register change.
    assert changes == {0x388, 0x38C, 0x390, 0x394, 0x3A0}
    assert [int(row["offset"], 0) for row in guards] == sorted(changes)
    for row in guards:
        offset = int(row["offset"], 0)
        assert not row["insert_after"] and row["omit"] == "false"
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, offset)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, offset)[0]
        reloc = "|".join(f"{kind}:{name}" for kind, name in refs.get(offset, ())) or "-"
        assert row["expected_relocations"] == row["replacement_relocations"] == reloc
    truth = list(struct.unpack(">274I", slot))
    assert list(bound_blob(fitted, bindings)) == truth
    checks = loader.GameMainResourceLoaderTests()
    checks.retail = truth
    checks.raw = list(bound_blob(raw, refs))
    with tempfile.TemporaryDirectory() as temp:
        checks.out = Path(temp)
        checks.test_02_full_reference_and_all_retail_words()
        checks.test_03_live_loops_and_cleanup_callbacks()
        for receipt in checks.out.glob("*.json"):
            print(receipt.stem, json.loads(receipt.read_text())["cases"], flush=True)

        text = (GAME / SOURCE).read_text()
        start = text.index("s32 func_1503CF20(s32 identity")
        body = text[start:text.index("\n}", start) + 2]
        # Give the tracing stub the production pointer parameter. It only records its address.
        harness = loader.NATIVE.replace(
            "s32 func_1503D368(u32 value,u32 base) {return record(3,value,",
            "typedef union Gfx Gfx;\nvoid func_1503D368(Gfx *value,u32 base) {record(3,(u32)value,")
        suffix = loader.NATIVE_REFERENCE + loader.NATIVE_MAIN
        for profile in ("-O0", "-O2", "-O3"):
            code, detail = checks.run_native("main" + profile, harness + body + suffix, profile)
            assert (code, detail) == (0, ""), (profile, code, detail)
        broken = body.replace("func_10004074(D_800D19A0[identity] - 0x38);", "")
        assert broken != body
        code, _ = checks.run_native("missing-free", harness + broken + suffix)
        assert code != 0
        assert body.count("failed |= 1;") == 1
        wrong_failure = body.replace("failed |= 1;", "failed |= 2;")
        code, _ = checks.run_native("wrong-failure", harness + wrong_failure + suffix)
        assert code != 0
        print("Native loader checks passed, missing-free and wrong-failure controls rejected")


if __name__ == "__main__":
    verify()
