"""Check the Init sound selector against IDO, the US ROM and a mask model."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_1000F568"
ENTRY = 0x1000F568


def images(tmp):
    obj = "build/src/init_EB00.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "selector.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 336 and len(refs) == 3 and refs == bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert len(rows) == 1 and int(rows[0]["offset"], 0) == 0xB8
    assert code[:184] == fitted[:184] and code[188:] == fitted[188:]
    assert code[184:188].hex() == "008c6824" and fitted[184:188].hex() == "004c6824"
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    at = elf_slot_offset(elf, ENTRY, 336)
    retail = rom[0xF568:0xF6B8]
    assert retail == elf[at:at+336] == struct.pack(">84I", *bound_blob(fitted, refs, symbols))
    at = elf_slot_offset(elf, 0x10011F7C, 8)
    assert elf[at:at+8] == rom[0x11F7C:0x11F84]
    assert rom[0x11F7C:0x11F80] == struct.pack(">I", 0x0C000000 | (ENTRY >> 2 & 0x3FFFFFF))
    return (struct.pack(">84I", *bound_blob(code, refs, symbols)), retail), symbols


def expected(index, count, mask, draw, enabled):
    if index >= 1762:
        return 1, mask
    if count == 1:
        return index, mask
    start = draw % count
    if not enabled:
        return index + start, mask
    if count >= 8:
        return index + start, (start + 1) & 255
    choices = (1 << count) - 1
    if not mask & 128 or not mask & choices:
        mask = 255
    selected = next(i % count for i in range(start, start + count) if mask & (1 << (i % count)))
    remaining = mask & ~(1 << selected)
    return index + selected, remaining if remaining & choices else mask ^ choices


def cases():
    for count in range(2, 8):
        for mask in range(256):
            for draw in range(count):
                yield 156, count, mask, draw, True
    for index in (0, 1761, 1762):
        for count in (1, 2, 7, 8, 31, 256):
            for draw in (0, 1, 0xFFFFFFFF):
                for enabled in (False, True):
                    yield index, count, 0x82, draw, enabled


def guest(tmp):
    variants, symbols = images(tmp)
    for code in variants:
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
        rng = symbols["func_150ADA20"]
        cpu.mem_map(0, 0x100000)
        cpu.mem_map(ENTRY & ~4095, 4096)
        cpu.mem_map(rng & ~4095, 4096)
        cpu.mem_write(ENTRY, code)
        calls = []

        def random_word(machine, pc, size, data):
            calls.append(pc)
            machine.reg_write(reg.UC_MIPS_REG_V0, draw)
            machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

        def initial_choice(machine, pc, size, data):
            assert machine.reg_read(reg.UC_MIPS_REG_V0) == machine.reg_read(reg.UC_MIPS_REG_A0)

        cpu.hook_add(UC_HOOK_CODE, random_word, begin=rng, end=rng)
        cpu.hook_add(UC_HOOK_CODE, initial_choice, begin=ENTRY + 184, end=ENTRY + 184)
        for number, case in enumerate(cases(), 1):
            index, count, mask, draw, enabled = case
            calls.clear()
            cpu.mem_write(symbols["D_80041F5C"] & 0x1FFFFFFF, struct.pack(">I", 0x60000 if enabled else 0))
            slot = 0x60000 + index
            cpu.mem_write(slot - 1, bytes([0xA5, mask, 0x5A]))
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80000)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x90000)
            cpu.reg_write(reg.UC_MIPS_REG_A0, index)
            cpu.reg_write(reg.UC_MIPS_REG_A1, count)
            cpu.emu_start(ENTRY, 0x90000, count=500)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x90000 and calls == [rng]
            result, byte = expected(*case)
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == result, case
            assert cpu.mem_read(slot - 1, 3) == bytes([0xA5, byte, 0x5A]), case
    print(number, "cases per guest image")


def native(tmp):
    src = (GAME / "src/init_EB00.c").read_text()
    start = src.index("s32 " + NAME + "(s32 baseIndex")
    body = src[start:src.index("\n}", start)+2]
    rows = ["{" + ",".join(str(int(n)) for n in (*case, *expected(*case))) + "}" for case in cases()]
    driver = r"""
#include <ultra64.h>
static const u32 cases[][7] = { @rows };
static s32 storage[441], *D_80041F5C;
static u32 draw, calls;
static s32 func_150ADA20(void) { calls++; return (s32)draw; }
@body
static int run(void) {
    u32 i;
    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        const u32 *c = cases[i];
        u8 *slot = (u8 *)storage + c[0];
        D_80041F5C = c[4] ? storage : NULL;
        *slot = c[2];
        draw = c[3];
        calls = 0;
        if ((u32)func_1000F568(c[0], c[1]) != c[5] || *slot != c[6] || calls != 1) return 1;
    }
    return 0;
}
""".replace("@rows", ",\n".join(rows))
    controls = (body.replace("0x80", "0x40"), body.replace("choiceCount < 8", "choiceCount < 7"),
                body.replace("available ^ choices", "available | choices"))
    assert len(set((body, *controls))) == 4
    path, exe = tmp / "test.c", tmp / "test"
    for variant in (body, *controls):
        path.write_text(driver.replace("@body", variant) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print(len(rows), "cases and three controls per native profile")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        guest(Path(directory))
        native(Path(directory))
