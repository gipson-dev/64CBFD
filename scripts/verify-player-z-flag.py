"""Verify the player Z flag callback against retail and unpatched IDO output."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_11FF10.c"
ENTRY = 0x150F33B0
SYMBOL = "func_150F33B0"


def compiler(folder):
    obj = f"build/{OWNER}.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f" -o {obj}.compact " in l]
    raw = folder / "raw.o"
    args = shlex.split(line)
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, SYMBOL)
    target, expected = payload(GAME / obj, SYMBOL)
    assert refs == expected and len(refs) == 2 and len(code) == len(target) == 72
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == SYMBOL]
    diff = [(i, x, y) for i, (x, y) in enumerate(zip(struct.unpack(">18I", code),
                                                   struct.unpack(">18I", target))) if x != y]
    assert diff == [(10, 0x31F9FFFE, 0x31F8FFFE), (12, 0xA099004F, 0xA098004F)]
    assert diff == [(int(r["offset"], 0)//4, int(r["expected"], 0),
                     int(r["replacement"], 0)) for r in rows]
    return code


def guest(code):
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    offset = elf_slot_offset(elf, ENTRY, 72)
    pos = ENTRY - 0x15000000 + 0x2D4B0
    retail = rom[pos:pos+72]
    assert elf[offset:offset+72] == retail
    assert rom[0x22DB40:0x22DB44] == struct.pack(">I", ENTRY)
    assert retail[:8] == bytes.fromhex("3c0e800e 8dcebff0")
    for body in (retail, retail[:8] + code[8:]):
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
        cpu.mem_map(0, 0x200000)
        cpu.mem_map(0x15000000, 0x200000)
        cpu.mem_write(ENTRY, body)
        cpu.mem_write(0xDBFF0, struct.pack(">I", 0x80100000))
        cpu.reg_write(reg.UC_MIPS_REG_RA, ENTRY + 72)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0x80120000)
        for z in [-float("inf"), -2000.0001220703125, -2000., -1999.9998779296875,
                  0., float("inf"), float("nan")]:
            cpu.mem_write(0x100300, struct.pack(">f", z))
            for flags in range(256):
                cpu.mem_write(0x12004E, bytes([17, flags, 19]))
                cpu.emu_start(ENTRY, ENTRY+72, count=20)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == ENTRY + 72
                expected = flags & ~1 if z < -2000 else flags | 1
                assert cpu.mem_read(0x12004E, 3) == bytes([17, expected, 19])
    print("1792 cases each for retail and raw IDO")


def native(folder):
    src = (GAME / OWNER).read_text()
    start = src.index("void func_150F33B0(")
    body = src[start:src.index("\n}", start)+2]
    code = '#include <ultra64.h>\nu8 *D_800DBFF0;\n' + body + r"""
static int run(void) {
    static f32 player[193] = {0};
    u8 record[81] = {0};
    f32 values[] = {-2001, -2000, -1999, 0, __builtin_nanf("")};
    D_800DBFF0 = (u8 *)player;
    for (int i = 0; i < 5; i++) {
        player[192] = values[i];
        for (int j = 0; j < 256; j++) {
            record[79] = j;
            func_150F33B0(record);
            if (record[79] != ((j & 254) + (i != 0))) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = folder/"test.c", folder/"test"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [("< -2000", "<= -2000"), ("& ~1", "& ~3"), ("|= 1", "|= 2")]:
        assert old in body and run(code.replace(old, new), "-O2") == 1
    print("1280 native cases per profile, three negative controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        guest(compiler(Path(tmp)))
        native(Path(tmp))
