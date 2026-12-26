"""Check the effect pair's IDO argument order and portable, sequenced draws."""
import os
from pathlib import Path
import runpy
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler


def exercise(directory, retail, linked):
    # The historical harness reads the dispatch table at import time.
    os.environ["CBFD_CALLBACK_EFFECT_PAIR_15070D24_OUT"] = str(directory)
    (directory / "callback-table-original-v17.bin").write_bytes(retail[1][0x3630:0x3630 + 171 * 4])
    from tools.tests import game_callback_effect_pair_15070d24_match_callers as pair
    from tools.tests import game_callback_effect_pair_15070d24_match_native as native
    from tools.tests import game_callback_effect_pair_15070d24_match_interfaces as interfaces

    assert pair.TABLE_WORDS[76] == pair.ENTRY == 0x15070D24
    programs = [struct.unpack_from(">143I", image[0], pair.ENTRY - 0x15000000)
                for image in (retail, linked)]
    for which, (address, name, _) in pair.PARENTS.items():
        offset = address - 0x15000000
        length = 112 if which else 64
        (directory / (name + "-original-v17.bin")).write_bytes(retail[0][offset:offset + length])

    source = GAME / "src/game_981E0.c"
    with patch.object(native, "SELECTED", source), patch.object(interfaces, "SELECTED", source), \
            patch.object(native, "variants", return_value=programs):
        head, body, support, cases, excluded = native.prepare()
    head = '#include "cbfd_function_names.h"\n' + head
    for opt in ("-O0", "-O2", "-O3"):
        assert native.build_run(head, body, support, "pair" + opt, opt)["exit"] == 0
    controls = {
        "order": body.replace("firstDraw =", "savedDraw =").replace(
            "secondDraw =", "firstDraw =").replace("savedDraw =", "secondDraw ="),
        "range": body.replace("% 156U", "% 155U"),
        "coordinate": body.replace("(s32)position.point.unk8", "(s32)position.point.unk4"),
    }
    for name, variant in controls.items():
        assert variant != body
        assert native.build_run(head, variant, support, name, "-O2")["exit"] == 11
    print(cases, "native cases per profile,", excluded, "guest-only cases, three controls", flush=True)

    seen = set()
    for count, case in enumerate(pair.corpus(), 1):
        models = [pair.Machine(words, case) for words in programs]
        expected, calls, obs = pair.reference(case, pair.fixture(case), models[0].before)
        for model in models:
            model.run()
            assert model.memory == expected and model.calls == calls
            assert model.observations == obs and model.f[20:] == model.saved_f
        assert pair.full(models[0]) == pair.full(models[1])
        seen.update(models[0].visits)
    assert set(range(pair.ENTRY, pair.ENTRY + 572, 4)) <= seen
    print(count, "direct cases per image", flush=True)

    seen = {0: set(), 1: set()}
    for count, case in enumerate(pair.corpus_callers(), 1):
        models = [pair.CallerMachine(words, case) for words in programs]
        expected, calls, obs = pair.caller_reference(case, pair.caller_fixture(case), models[0])
        for model in models:
            model.run()
            assert pair.public(model.memory) == expected and model.calls == calls
            assert model.observations == obs and model.f[20:] == model.saved_f
        assert pair.full(models[0]) == pair.full(models[1])
        seen[case.which].update(models[0].visits)
    for which, (address, _, _) in pair.PARENTS.items():
        assert set(range(address, address + (112 if which else 64), 4)) <= seen[which]
    print(count, "connected caller cases per image")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game_981E0.c.o": [("func_15070D24", 572, 22)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == retail
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exercise(Path(tmp), retail, linked)
