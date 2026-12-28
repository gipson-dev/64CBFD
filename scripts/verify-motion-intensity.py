"""Verify motion intensity scaling, the complete US slot and its caller."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_150CDB6C"
ENTRY = 0x150CDB6C
CALLER = 0x150C851C
SOURCE = "src/game/generated_FA360.c"


def check_build(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and line.endswith(" " + SOURCE)]
    raw = tmp / "intensity.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 64 and len(refs) == 4
    assert (code, refs) == payload(GAME / obj, NAME)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(r["function"] == NAME for r in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    assert symbols[NAME] == ENTRY
    for address, size in [(ENTRY, 68), (CALLER, 64)]:
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x14FD2B50
        assert elf[pos:pos+size] == rom[offset:offset+size]
    body = struct.pack(">16I", *bound_blob(code, refs, symbols))
    assert body + bytes(4) == rom[0xFB01C:0xFB060]
    assert body[-8:] == struct.pack(">II", 0x03E00008, 0)
    assert struct.unpack_from(">II", rom, 0xF5A04) == (0x0D4336DB, 0x02202025)
    return body, rom[0xF59CC:0xF5A0C]


def guest(body, caller):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, body)
    cpu.mem_write(CALLER, caller)
    cpu.mem_write(0xBE4E0, struct.pack(">I", 0x60000))
    status = reg.UC_MIPS_REG_CP0_STATUS
    cpu.reg_write(status, cpu.reg_read(status) | 0x20000000)
    total = 0
    for scale in (0.125, -0.75, 1.25):
        cpu.mem_write(0xA07A4, struct.pack(">f", scale))
        for pointer in (0, 0x30000):
            cpu.mem_write(0x88870, struct.pack(">I", pointer))
            for value in [-2147483648, -1, *range(256), 256, 2147483647]:
                expected = bytearray(b"\xa5" * 64)
                cpu.mem_write(0x30000, bytes(expected))
                if pointer and 0 <= value <= 255:
                    struct.pack_into(">f", expected, 0x2C, scale * value)
                cpu.reg_write(reg.UC_MIPS_REG_A0, value & 0xFFFFFFFF)
                cpu.reg_write(reg.UC_MIPS_REG_SP, 0x100000)
                cpu.emu_start(CALLER, CALLER + 64, count=50)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == CALLER + 64
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x100000 - 48
                assert cpu.reg_read(reg.UC_MIPS_REG_S1) == value & 0xFFFFFFFF
                assert cpu.mem_read(0x30000, 64) == expected
                total += 1
    print(total, "guest caller cases")


DRIVER = r"""
static f32 state[16];
u8 *D_80088870;
f32 D_800A07A4;
int run(void) {
    int i, value, present, j;
    const f32 scales[] = {0.125f, -0.75f, 1.25f};
    for (j = 0; j < 3; j++) {
        D_800A07A4 = scales[j];
        for (present = 0; present <= 1; present++) {
            D_80088870 = present ? (u8 *)state : 0;
            for (value = -1; value <= 256; value++) {
                for (i = 0; i < 16; i++) state[i] = 987.0f;
                func_150CDB6C(value);
                for (i = 0; i < 16; i++) {
                    f32 expected = 987.0f;
                    if (present && i == 11 && (unsigned)value < 256)
                        expected = scales[j] * value;
                    if (state[i] != expected) return 1;
                }
            }
        }
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    start = text.index("void " + NAME + "(")
    body = text[start:text.index("\n}", start)+2]
    header = "#include <ultra64.h>\nextern u8 *D_80088870;\nextern f32 D_800A07A4;\n"
    src, exe = tmp / "native.c", tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("state + 4", "state + 8"),
                         ("< 0x100", "< 0xFF"), (">= 0", "> 0")]:
            assert old in body
            src.write_text(header + body.replace(old, new) + DRIVER + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", src, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
    print("1548 native cases and three controls per profile")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        guest(*check_build(tmp))
        native(tmp)
