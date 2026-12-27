"""Recompile the packed scalar callback and check the US installation and callers."""
from pathlib import Path
import tempfile
from types import SimpleNamespace

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_packed_scalar_15115f68_oracle as oracle


def verify():
    name = "func_15115F68"
    obj = "build/src/game/generated_142560.c.o"
    check_compiler({obj: [(name, 240, 2)]})
    code, refs = payload(GAME / obj, name)
    source = (GAME / "src/game/generated_142560.c").read_text()
    start = source.index("void func_15115F68(u8 *state) {")
    core = SimpleNamespace(ROOT=GAME.parent, ROM=0x143418,
                           SELECTED=source[start:source.index("\n}", start)+2])
    elf = (GAME / "build/conker.us.elf").read_bytes()
    off = elf_slot_offset(elf, oracle.ENTRY, 240)
    rom = (GAME / "conker.us.bin").read_bytes()
    assert elf[off:off+240] == rom[core.ROM:core.ROM+240]
    # check_compiler established byte and relocation equality before replay.
    streams = dict(raw=code, refs=refs, normal=code, normal_refs=refs)
    print(oracle.guest(core, streams), flush=True)
    print(oracle.connections(core, streams), flush=True)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        print(oracle.native(core, Path(folder)))


if __name__ == "__main__":
    verify()
