"""Check the sound selector's seven-word interface and modulo-32 shifts."""
from pathlib import Path
import struct
import tempfile
from types import SimpleNamespace

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_sound_record_1509f354_oracle as sound

OWNER = "src/game/generated_CBDB0.c"
OBJ = f"build/{OWNER}.o"
NAME = "func_1509F354"


def verify(tmp):
    check_compiler({OBJ: [(NAME, 296, 4)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for addr, offset, size in [(sound.ENTRY, 0xCC804, 296), (0x1509F0C0, 0xCC570, 56),
                               (0x1509F238, 0xCC6E8, 16)]:
        start = elf_slot_offset(elf, addr, size)
        assert elf[start:start + size] == rom[offset:offset + size]

    code, refs = payload(GAME / OBJ, NAME)
    retail = struct.unpack_from(">74I", rom, 0xCC804)
    assert tuple(bound_blob(code, refs, sound.symbols())) == retail
    # The unguarded compiler and production streams are identical.
    streams = dict(normal=code, normal_refs=refs, raw=code, refs=refs, retail_words=retail)
    source = (GAME / OWNER).read_text()
    start = source.index("/* IDO emits SRLV")
    end = source.index("#undef SOUND_SHIFT", start) + len("#undef SOUND_SHIFT")
    core = SimpleNamespace(ROOT=GAME.parent, SELECTED=source[start:end], bound_blob=bound_blob)
    print(sound.guest(core, streams), flush=True)
    print("caller cases", sound.connected(core, streams)["cases"], flush=True)
    print(sound.native(core, tmp))


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
