"""Verify the actor channel classifier and the two-channel update chain."""
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_slot_byte_update_match as slot
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_58F80.c"
OBJ = f"build/{OWNER}.o"
NAME = "func_1502EE8C"


def native(tmp):
    source = (GAME / OWNER).read_text()
    start = source.index("s32 " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    prefix = "#include <ultra64.h>\nu8 D_800CC33A[26 * 0x32C];\n"
    harness = """
static int run(void) {
    int slot, channel, value;
    for (slot = 0; slot < 26; slot++) {
        for (channel = 0; channel < 2; channel++) {
            for (value = 0; value < 256; value++) {
                D_800CC33A[slot * 0x32C + channel] = value;
                if (func_1502EE8C(slot, channel) != (value < 4 ? value & 1 : 2)) return 1;
            }
        }
    }
    return 0;
}
"""
    def run(text, opt):
        path, exe = tmp / "channel.c", tmp / "channel"
        path.write_text(prefix + text + harness + START)
        subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(body, opt) == 0
    for old, new in [(">= 4", ">= 3"), ("value - 2", "value - 1"), ("+ channel", "+ 0")]:
        assert run(body.replace(old, new), "-O2") == 1


def verify():
    check_compiler({OBJ: [(NAME, 104, 2)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, count):
        start = slot.elf_slot_offset(elf, addr, count * 4)
        offset = addr - 0x15000000 + 0x2D4B0
        assert elf[start:start + count*4] == rom[offset:offset + count*4]
        return list(struct.unpack_from(f">{count}I", elf, start))

    words = linked(slot.CLASSIFIER, 26)
    assert list(bound_blob(*payload(GAME / OBJ, NAME), {"D_800CC33A": slot.ACTORS + 0x6A})) == words
    visited = set()
    for index in range(26):
        memory = slot.fixture(index)
        for channel in (0, 1):
            address = slot.ACTORS + index * 0x32C + 0x6A + channel
            for value in range(256):
                memory[address] = value
                model = slot.SlotOracle(words, memory, index, entry=slot.CLASSIFIER,
                                        arguments=(index, channel)).run()
                assert model.r[2] == (value & 1 if value < 4 else 2)
                assert model.memory[address] == value and not model.calls
                visited.update(model.visits)
    assert visited == set(range(slot.CLASSIFIER, slot.CLASSIFIER + 104, 4))
    print("13312 guest cases, visited", len(visited), flush=True)
    test = slot.GameSlotByteUpdateMatchTests()
    test.root, test.rom = GAME.parent, rom
    test.paths = {"elf": "conker/build/conker.us.elf"}
    test.classifier = words
    test.final = linked(slot.FINAL, 80)
    test.dispatcher = linked(slot.dispatch.ENTRY, 88)
    test.linked = linked(slot.screen.ENTRY, 74)
    test.retail = list(struct.unpack_from(">74I", rom, 0x5C3A4))
    assert test.linked == test.retail
    test.assert_callees = [(words, 0x5C33C, 26), (test.final, 0xAB870, 80),
                           (test.dispatcher, 0x59234, 88)]
    test.receipt = lambda name, **data: print(name, data["cases"], flush=True)
    test.test_09_actual_banked_classifier_and_final_actor_flags()
    test.test_11_actual_dispatcher_slot_forwarding_and_call_gates()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
    verify()
