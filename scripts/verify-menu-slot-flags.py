"""Verify menu command 2, including nullable and shared resource slots."""
import csv
from itertools import product
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import symbol_rows, elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = "src/game/generated_E4070.c"
NAME = "func_150B6D34"
ENTRY = 0x150B6D34


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert "--preserve-relocation-order " + NAME in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "slots.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 68 and code == fitted and len(refs) == 6
    assert list(refs.items()) == list(bindings.items())
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert all(r["function"] != NAME for r in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols["D_800D98A4"] == symbols["D_800D9898"] + 12
    assert list(refs) == [0, 12, 4, 8, 52, 56]
    assert struct.unpack_from(">H", code, 10)[0] == 12
    linked = struct.pack(">17I", *bound_blob(code, refs, symbols, elf_order=True))
    assert linked == rom[0xE41E4:0xE4228]
    caller = 0x150B6BC0
    at = elf_slot_offset(elf, caller, 440)
    assert elf[at:at+440] == rom[0xE4070:0xE4228]
    table = elf_slot_offset(elf, 0x8009FD00, 40)
    assert struct.unpack_from(">I", elf, table+4)[0] == 0x150B6C08
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x150B6000, 4096)
    cpu.mem_write(caller, elf[at:at+440])
    cpu.mem_write(0x9FD00, elf[table:table+40])
    for slots in product(range(4), repeat=3):
        initial = bytearray([0xA5] * 512)
        initial[0] = 2
        for i, index in enumerate(slots):
            address = 0x800D9890 + 64 * index if index else 0
            struct.pack_into(">I", initial, 28 + 4*i, address)
        expected = initial.copy()
        expected[0] = 3
        for index in set(slots) - {0}:
            struct.pack_into(">I", expected, 64*index+32, 1)
        for start in (ENTRY, caller):
            cpu.mem_write(0xD9890, bytes(initial))
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80000)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x150B6FF0)
            cpu.emu_start(start, 0x150B6FF0, count=100)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x150B6FF0
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80000
            assert cpu.mem_read(0xD9890, 512) == expected, slots


def native(tmp):
    from tools.tests.test_game_projected_packet_draw import native_command
    from tools.tests.test_game_row_destination_fill import START

    text = (GAME / UNIT).read_text()
    start = text.index("void " + NAME + "(void) {")
    body = text[start:text.index("\n}", start)+2]
    header = """#include <ultra64.h>
u8 D_800D9890;
u8 *D_800D9898[10];
s32 records[4][16];
"""
    harness = """
int run(void) {
    int i, j, mask, wanted[4];
    for (mask = 0; mask < 64; mask++) {
        D_800D9890 = 2;
        for (i = 0; i < 4; i++) {
            wanted[i] = 0;
            for (j = 0; j < 16; j++) records[i][j] = -1;
        }
        for (i = 0; i < 10; i++) D_800D9898[i] = (u8 *)records[0];
        for (i = 0; i < 3; i++) {
            int index = (mask >> (2*i)) & 3;
            D_800D9898[5+i] = index ? (u8 *)records[index] : NULL;
            if (index) wanted[index] = 1;
        }
        func_150B6D34();
        if (D_800D9890 != 3) return 1;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 16; j++)
                if (records[i][j] != ((j == 8 && wanted[i]) ? 1 : -1)) return 2;
    }
    return 0;
}
"""
    unit = tmp / "slots.c"
    exe = tmp / "slots"
    for opt, candidate, status in [
        ("-O0", body, 0), ("-O2", body, 0), ("-O3", body, 0),
        ("-O2", body.replace("slot + 5", "slot + 4"), 2),
        ("-O2", body.replace("9890 = 3", "9890 = 2"), 1),
    ]:
        unit.write_text(header + candidate + harness + START)
        subprocess.run([*native_command(opt), unit, "-o", exe], cwd=GAME.parent, check=True)
        assert subprocess.run([exe], timeout=30).returncode == status


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        images(Path(folder))
        native(Path(folder))
    print("17 words, 128 guest cases, 64 native cases per profile, two controls")
