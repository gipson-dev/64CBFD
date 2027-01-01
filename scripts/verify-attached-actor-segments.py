"""Verify the attached actor segment emitter directly from unpatched IDO output."""
import struct

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob


def main():
    owner = "build/src/game/generated_E2DA0.c.o"
    name = "func_150B6110"
    check_compiler({owner: [(name, 832, 17)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {key: row[1] for _, key, row, _ in symbol_rows(elf) if key}
    assert symbols[name] == 0x150B6110
    words = tuple(bound_blob(*payload(GAME / owner, name), symbols))
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(0xE35C0)
        assert words == struct.unpack(">208I", rom.read(832))
    print("emitAttachedActorSegments matches 208 retail words with 17 relocation sites and no guards")


if __name__ == "__main__":
    main()
