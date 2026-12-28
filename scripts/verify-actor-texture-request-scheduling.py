"""Compare the packed texture request and both callers with the US image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_15116110"
ENTRY, RECORD, ANIMATE = 0x15116110, 0x150C7968, 0x1511A6FC
WRAPPER, REGISTER, UPDATE = 0x15195FB0, 0x15195DD4, 0x1511A494
SOURCE = "src/game/generated_142560.c"


def programs(tmp):
    target = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {target}.compact " in line]
    obj = tmp / "request.o"
    subprocess.run([*cmd[:-2], obj, SOURCE], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / target, NAME)
    assert refs == bindings and len(refs) == 1
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert [int(r["offset"], 0) for r in csv.DictReader(ledger)
                if r["function"] == NAME] == [48, 52, 56]
    words = list(struct.unpack(">27I", code))
    assert words[12:15] == [0x318D00FF, 0x310900FF, 0x30AF7FFF]
    words[12:15] = [words[14], words[12], words[13]]
    assert struct.pack(">27I", *words) == fitted
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    image = {}
    for pc, size in [(ENTRY, 108), (RECORD, 84), (ANIMATE, 60), (WRAPPER, 64)]:
        assert symbols[f"func_{pc:08X}"] == pc
        start = elf_slot_offset(elf, pc, size)
        pos = pc - 0x15000000 + 0x2D4B0
        image[pc] = elf[start:start + size]
        assert image[pc] == rom[pos:pos + size]
    assert struct.pack(">27I", *bound_blob(fitted, bindings, symbols)) == image[ENTRY]
    return image, struct.pack(">27I", *bound_blob(code, refs, symbols)), symbols["D_800DBEF4"]


def guest(image, global_ptr):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000, 0x100000)
    for pc, data in image.items():
        cpu.mem_write(pc, data)
    actor, state, handle, stop = 0x20000, 0x30000, 0x40000, 0x50000
    cpu.mem_write(global_ptr & 0x1FFFFFFF, struct.pack(">I", state))
    cpu.mem_write(state + 0x21C, b"\xFA\xB0")
    calls = []

    def hook(machine, pc, size, user):
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
        if pc == REGISTER:
            stack = cpu.reg_read(reg.UC_MIPS_REG_SP)
            assert stack == sp - 80 - (24 if entry != ENTRY else 0)
            calls.append(args + struct.unpack(">3I", cpu.mem_read(stack + 16, 12)))
            cpu.mem_write(actor + 0x3C, b"\xFF" * 4)
            cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        else:
            assert args[:3] == (actor, actor + 128, actor + 132)
            calls.append("update")
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0xDEADBEEF)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (REGISTER, UPDATE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    count = 0
    for entry in (ENTRY, RECORD, ANIMATE):
        for i in range(256):
            for mode in range(8):
                packed = (i << 24) | ((i * 73 & 255) << 16) | ((i * 313 + mode * 32768) & 65535)
                old, result = (handle if mode & 2 else 0), (handle if mode & 4 else 0)
                expected = bytearray(160)
                expected[0x73] = (mode & 1) << 2
                for offset, value in [(28, 0x12345678), (60, packed), (124, old)]:
                    struct.pack_into(">I", expected, offset, value)
                cpu.mem_write(actor, bytes(expected))
                cpu.mem_write(handle + 19, b"\x11")
                calls.clear()
                sp = 0x80000 + 8 * (mode & 1)
                cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
                cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
                cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
                cpu.emu_start(entry, stop, count=128)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
                events = []
                if not old and (entry != ANIMATE or packed):
                    signed = packed if packed < 2**31 else packed - 2**32
                    events.append((0x12345678, packed & 32767, (signed >> 15) & 0xFFFFFFFF,
                                   0xFFFFFFFF, 0, i, (packed >> 16) & 255))
                    struct.pack_into(">I", expected, 124, result)
                    struct.pack_into(">I", expected, 60, 0)
                if entry == ANIMATE:
                    events.append("update")
                assert calls == events and cpu.mem_read(actor, 160) == expected
                wrote = entry == RECORD and not (mode & 1) and (old or result)
                assert cpu.mem_read(handle + 19, 1)[0] == (0xAB if wrote else 0x11)
                count += 1
    print(count, "guest cases passed", flush=True)


DRIVER = r"""
#include <ultra64.h>
static s32 actor[40], calls, bad, result;
static s32 func_15195FB0(u8 *a, s32 id, s32 scale, s32 occurrence, s32 separate, s32 x, s32 y) {
    u32 p = actor[15];
    if (a != (u8 *)actor || id != (s32)(p & 32767) || scale != actor[15] >> 15 ||
        occurrence != -1 || separate || x != (s32)(p >> 24) || y != (s32)((p >> 16) & 255)) bad = 1;
    calls++;
    actor[15] = -1;
    return result;
}
@body
static int run(void) {
    u32 i, mode;
    for (i = 0; i < 65536; ++i) for (mode = 0; mode < 4; ++mode) {
        s32 word = (i << 16) | ((i * 313U) & 65535);
        actor[15] = word;
        actor[31] = mode & 1;
        calls = 0;
        result = mode & 2 ? 0x81234567U : 0;
        func_15116110((u8 *)actor);
        if (bad || calls != !(mode & 1)) return 1;
        if (actor[15] != (mode & 1 ? word : 0) || actor[31] != (mode & 1 ? 1 : result)) return 2;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    start = source.index("void func_15116110(u8 *actor) {")
    body = source[start:source.index("\n}", start) + 2]
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in [(body, 0), (body.replace("packed >> 15", "(packed >> 15) & 1"), 1),
                                  (body.replace("field13 = packed >> 16", "field13 = packed >> 24"), 1)]:
            path = tmp / "request.c"
            path.write_text(DRIVER.replace("@body", variant) + START)
            exe = tmp / "request"
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=30).returncode == expected
        print(opt, "262144 native cases and two controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        image, raw, global_ptr = programs(tmp)
        guest(image, global_ptr)
        guest({**image, ENTRY: raw}, global_ptr)
        native(tmp)
