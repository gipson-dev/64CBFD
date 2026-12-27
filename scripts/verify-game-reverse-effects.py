"""Replay both reversed-velocity constructors with the retail wrapper fixtures."""
import csv
from importlib import import_module
from pathlib import Path
import tempfile

from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def verify(tmp, tag, owner, symbol):
    def fixture(kind):
        return import_module(f"tools.tests.game_twin_effect_constructors_{tag}_{kind}")

    guest, native, wrapper = map(fixture, ("oracle", "native", "window"))
    unit = f"reverse_effect_{tag}"
    key = f"{guest.ENTRY:08X}"
    name = f"func_{key}"
    obj = f"build/src/game/generated_{owner}.c.o"
    raw = compile_literal_slot(tmp, obj, unit, symbol, 0.13000001, guest.ENTRY, 328)
    assert raw == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(r["function"] != name for r in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for addr, size in [(guest.ENTRY, 328), (wrapper.START, wrapper.END - wrapper.START)]:
        pos = elf_slot_offset(elf, addr, size)
        offset = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos + size] == rom[offset:offset + size]
    # Supply the current padded owner and native branch to the historical fixtures.
    guest.out = native.out = tmp
    (tmp / f"variant_{key}.o").write_bytes((GAME / obj).read_bytes())
    source = (GAME / f"src/game/{unit}.c").read_text()
    (tmp / f"variant_{key}_source.c").write_text(source)
    result = guest.main()
    assert result["cases"] == 416 and result["retail_words_visited"] == 82
    assert wrapper.main()["cases"] == 416
    profiles = native.main()["profiles"]
    assert set(profiles) == {"-O0", "-O2", "-O3"}
    assert all(p["cases"] == 416 and p["negative_controls"] == 12 and p["UBSan"]
               for p in profiles.values())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch), "a", "1D92F0", "D_800A9DD4")
        verify(Path(scratch), "b", "1E2180", "D_800AA3E8")
