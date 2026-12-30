"""Check compiler output and replay projected alpha through the actor dispatcher."""
from pathlib import Path
import struct
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_alpha_shading_match as m

OBJ = "build/src/game/generated_58F80.c.o"


def replay(source, raw, linked, out):
    case = m.GameActorAlphaShadingMatchTests()
    case.root = GAME.parent
    case.out = case.path = out
    case.coverage = set()
    case.rom = (GAME / "conker.us.bin").read_bytes()
    case.elf = linked.read_bytes()

    def slot(entry, offset, size):
        pos = m.elf_slot_offset(case.elf, entry, size)
        body = case.elf[pos:pos + size]
        assert body == case.rom[offset:offset + size], hex(entry)
        return list(struct.unpack(f">{size // 4}I", body))

    case.current = slot(m.screen.ENTRY, m.screen.ROM, 500)
    case.retail = list(struct.unpack_from(">125I", case.rom, m.screen.ROM))
    case.raw = bound_blob(*payload(raw, m.screen.FUNCTION), m.S)
    assert case.raw == case.current
    case.helpers = {}
    for entry, offset, size in ((m.MATRIX, 0xD4E10, 160), (m.WRAPPER, 0xD4EB0, 20),
                                (m.CONTINUATION, 0xD4EC4, 52)):
        for i, word in enumerate(slot(entry, offset, size)):
            case.helpers[entry + 4 * i] = word
    case.caller = slot(m.dispatch.screen.ENTRY, m.dispatch.screen.ROM, 704)
    case.rgb = slot(m.RGB, 0x5A9FC, 228)
    text = source.read_text()
    start = text.index("void func_1502D630(u8 *actor,")
    case.fixture = m.native_fixture(text[start:text.index("\n}", start) + 2])
    case.test_01_full_guest_reciprocals_clamps_rounding_and_unsigned_cuts()
    case.test_02_nonfinite_edges_with_explicit_bounded_FP_model()
    case.test_03_real_matrix_association_and_private_aliases_faults()
    case.test_06_actual_native32_complete_C()
    case.test_08_complete_banked_dispatch_shading_matrix_connection()
    print(f"Actor alpha passed, {len(case.coverage)} guest instructions covered")


if __name__ == "__main__":
    check_compiler({OBJ: [(m.screen.FUNCTION, 500, 19)]})
    with tempfile.TemporaryDirectory() as tmp:
        replay(GAME / "src/game/generated_58F80.c", GAME / OBJ,
               GAME / "build/conker.us.elf", Path(tmp))
