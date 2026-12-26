"""Verify object event delivery and indexed callback dispatch through retail table entries."""
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, STOP, SP = 0x15000000, 0x15001000, 0x180000
TARGETS = {
    "build/src/game_981E0.c.o": [("func_150717E0", 80, 3)],
    "build/src/game_18D770.c.o": [("func_151635A8", 92, 2)],
}


def guest(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    read, write = cpu.reg_read, cpu.reg_write

    alloc, first, second, callback = 0x15083E90, 0x15131D4C, 0x151494E0, 0x151640C0
    obj = 0x110000
    calls = []

    def word(address):
        return int.from_bytes(cpu.mem_read(address, 4), "big")

    def service(cpu, pc, size, context):
        args = tuple(read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2))
        calls.append(pc)
        if pc == alloc:
            assert args[0] == 0x12
            write(reg.UC_MIPS_REG_V0, allocated)
        elif pc == callback:
            assert args == (obj, value, flag)
        else:
            assert args[:2] == (SP - 8, 0x43)
            assert word(SP - 8) == obj and cpu.mem_read(SP - 4, 1)[0] == flag
        write(reg.UC_MIPS_REG_A0, 0xDEADBEEF)
        write(reg.UC_MIPS_REG_A1, 0)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for address in (alloc, first, second, callback):
        cpu.hook_add(UC_HOOK_CODE, service, begin=address, end=address)

    def invoke(entry, arg, expected):
        calls.clear()
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, arg)
        write(reg.UC_MIPS_REG_A1, value)
        write(reg.UC_MIPS_REG_A2, 0xABCDEF00 | flag)
        cpu.emu_start(word(entry), STOP, count=100)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        assert calls == expected

    assert word(0x862D8) == 0x150717E0 and word(0x8B1CC) == 0x151635A8
    assert word(0x8B370) == 0 and word(0x8B378) == callback
    for flag in range(256):
        value = (flag * 0x01010101) ^ 0x80000000
        cpu.mem_write(obj + 0x3B, bytes([flag]))
        for allocated in (0, obj):
            invoke(0x862D8, value, [alloc, first, second] if allocated else [alloc])
        for index in (0, 2):
            cpu.mem_write(obj + 0x25, bytes([index]))
            invoke(0x8B1CC, obj, [callback] if index else [])


def native():
    source = r"""
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static struct127 actor;
static struct225 object;
static int success, stage, bad, address, hits, value;
static struct127 *func_15083E90(int type) {
    if (stage++ != 0 || type != 0x12) bad = 1;
    return success ? &actor : 0;
}
static void func_15131D4C(s32 *event, s32 tag) {
    address = (s32)event;
    if (stage++ != 1 || tag != 0x43 || event[0] != (s32)&actor ||
        ((u8 *)event)[4] != actor.unique_id) bad = 1;
}
static void func_151494E0(s32 event, u8 tag) {
    if (stage++ != 2 || tag != 0x43 || event != address) bad = 1;
}
static s32 handler(struct225 *p, s32 v, u8 flag) {
    hits++;
    if (p != &object || v != value || flag != actor.unique_id) bad = 1;
    return -1;
}
static s32 (* volatile D_8008B370[3])(struct225 *, s32, u8) = {0, 0, handler};
"""
    for obj, ((name, _, _),) in TARGETS.items():
        unit = (GAME / obj.removeprefix("build/").removesuffix(".o")).read_text()
        source += re.search(r"^\w+ " + name + r"\([^;{}]*\) \{.*?^}", unit, re.M | re.S)[0] + "\n"
    source += r"""
static int run(void) {
    for (int i = 0; i < 256; i++) {
        actor.unique_id = i;
        value = i - 128;
        for (success = 0; success <= 1; success++) {
            stage = hits = 0;
            sendAllocatedObjectEvent(value);
            if (bad || stage != (success ? 3 : 1)) return 1;
            object.unk25 = 2 * success;
            dispatchObjectCallback(&object, value, i);
            if (bad || hits != success) return 2;
        }
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, code):
            subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new, code in [("0x12);", "0x13);", 1),
                               ("eventAddress, 0x43", "eventAddress, 0x42", 1),
                               ("object, value, flag);", "object, value, flag ^ 1);", 2)]:
            assert old in source and run("-O2", source.replace(old, new)) == code


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880], rom[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == retail
    guest(*retail)
    guest(*linked)
    native()
    print("512 event and 512 callback cases per image and native profile, three controls")
