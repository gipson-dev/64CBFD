"""Verify the actor callback row selector, switch table and immediate caller under WSL."""
import csv
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_1BFCB0.c"
NAME = "func_151928B0"
ENTRY = 0x151928B0
CALLER = 0x15192800
TABLE = 0x800A8160
MASK = 0x1510F8CC


def images(tmp):
    target = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and " -o " + target + ".compact " in line]
    obj = tmp / "selector.o"
    subprocess.run(cmd[:-2] + [obj, cmd[-1]], cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open() as f:
        assert not any(r["function"] == NAME for r in csv.DictReader(f))
    raw, refs = payload(obj, NAME)
    assert refs == {48: [("R_MIPS_HI16", ".rodata")], 56: [("R_MIPS_LO16", ".rodata")]}
    symbol = "jtbl_800A8160_game"
    bindings = {i: [(ops[0][0], symbol)] for i, ops in refs.items()}
    assert (raw, bindings) == payload(GAME / target, NAME)
    assert payload(obj, "func_15192800") == payload(GAME / target, "func_15192800")
    body = struct.pack(">26I", *bound_blob(raw, bindings, {symbol: TABLE}))
    # All five table entries must point at the common case body in this owner.
    data = tmp / "table"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", obj, data],
                   check=True)
    offsets = struct.unpack_from(">5I", data.read_bytes())
    assert offsets == (0xF4,) * 5
    rel = subprocess.check_output(["mips-linux-gnu-readelf", "-Wr", obj], text=True)
    section = rel.split("'.rel.rodata'", 1)[1].split("Relocation section")[0]
    sites = re.findall(r"^([0-9a-f]+)\s+\w+\s+R_MIPS_32\s+0+\s+\.text\b", section, re.M)
    assert [int(s, 16) for s in sites] == list(range(0, 20, 4))
    table = struct.pack(">5I", *(CALLER + i for i in offsets))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, size):
        at = elf_slot_offset(elf, addr, size)
        off = 0x24CC20 if addr == TABLE else addr - 0x15000000 + 0x2D4B0
        assert elf[at:at+size] == rom[off:off+size]
        return rom[off:off+size]

    assert table == linked(TABLE, 20)
    assert body + bytes(8) == linked(ENTRY, 112)
    caller = linked(CALLER, 176)
    assert struct.unpack_from(">I", caller, 20)[0] == 0x0D464A2C
    return body, table, caller, linked(MASK, 12)


def guest(body, table, caller, mask):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(CALLER, caller + body)
    cpu.mem_write(TABLE & 0x1FFFFFFF, table)
    cpu.mem_write(MASK, mask)
    actor, output, end = 0x30000, 0x31000, 0x15000000

    def call(entry):
        cpu.reg_write(reg.UC_MIPS_REG_RA, end)
        cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
        cpu.reg_write(reg.UC_MIPS_REG_A1, output)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x70000)
        cpu.reg_write(reg.UC_MIPS_REG_V0, 0xFE)
        cpu.emu_start(entry, end, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    for r in range(2):
        cpu.mem_write(0x8F860 + 4*r, struct.pack(">I", 0x32000 + 16*r))
        for col in (1, 2, 3):
            slot = 4*r + col
            address = 0x33000 + slot*8
            cpu.mem_write(0x32000 + slot*4, struct.pack(">I", address))
            cpu.mem_write(address, struct.pack(">II", 0x03E00008, 0x24020010 + slot))
    for kind in range(256):
        cpu.mem_write(actor + 4, bytes([kind]))
        valid = kind <= 4 or kind == 0x53
        row = int(kind == 0x53)
        cpu.mem_write(output, bytes([0xA5]) * 4)
        assert call(ENTRY) == valid
        assert cpu.mem_read(output, 4) == struct.pack(">I", row if valid else 0xA5A5A5A5)
        # Each modeled callback returns its unique row and column in v0.
        for cls, world, col in [(0, 0, 1), (5, 19, 1), (5, 20, 2), (6, 20, 3)]:
            cpu.mem_write(actor + 0x184, struct.pack(">I", 0x8000 | cls))
            cpu.mem_write(0xBE9F0, struct.pack(">I", world))
            assert call(CALLER) == (16 + row * 4 + col if valid else 0)

DRIVER = """
s32 D_800BE9F0;
s32 func_1510F8CC(s32 flags) { return flags & 31; }
static int called;
static void first(u8 *actor) { called = 1; }
static void second(u8 *actor) { called = 2; }
static ClassCallback1BFCB0 rows[2][4] = {{0, first}, {0, second}};
ClassCallback1BFCB0 *D_8008F860[] = {rows[0], rows[1]};
int run(void) {
    s32 actor[100] = {0};
    int type;
    for (type = 0; type < 256; type++) {
        s32 row = -1;
        int expected = type < 5 ? 0 : type == 83 ? 1 : -1;
        ((u8 *)actor)[4] = type;
        if (func_151928B0((u8 *)actor, &row) != (expected >= 0) || row != expected)
            return 1;
        called = 0;
        func_15192800(actor, 0);
        if (called != expected + 1) return 2;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    path, exe = tmp / "selector.c", tmp / "selector"
    for opt in ("-O0", "-O2", "-O3"):
        for text, status in [(source, 0), (source.replace("case 0x53:", "case 0x52:"), 1),
                             (source.replace("selected = 0;\n            break;",
                                             "*row = 0; selected = 0;\n            break;"), 1)]:
            path.write_text(text + DRIVER + START)
            subprocess.run(native_command(opt) + [path, "-o", exe], cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        guest(*images(tmp))
        native(tmp)
        print("26 direct instructions, 5 jump targets, 256 types, 1024 dispatcher cases, 3 native profiles")
