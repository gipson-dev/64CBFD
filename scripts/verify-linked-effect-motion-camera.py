"""Verify direct IDO emission, Game call sites, linked effects and camera smoothing."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_event_link_dispatch_match as link
from tools.tests.test_game_projected_packet_draw import native_command

TARGETS = {
    "build/src/game/generated_1FA770.c.o": [("func_151CD3CC", 244, 2)],
    "build/src/game/generated_142560.c.o": [("func_1511650C", 892, 23)],
    "build/src/game/generated_15B5F0.c.o": [("func_1512E140", 876, 8)],
}


def check_sites(text, data):
    for entry, sites in [
        (0x151CD3CC, []),
        (0x1511650C, [0xEB6EC, 0xF4D68, 0xF4D78]),
        (0x1512E140, [0x14E91C, 0x14F558, 0x14F89C, 0x14F8C8, 0x14FF68, 0x15CBF8, 0x15CFBC]),
    ]:
        jal = struct.pack(">I", 0x0C000000 | ((entry >> 2) & 0x3FFFFFF))
        assert [m.start()+0x2D4B0 for m in re.finditer(re.escape(jal), text)
                if m.start() % 4 == 0] == sites
    assert struct.unpack_from(">I", data, 0x22F410-0x2275E0)[0] == 0x151CD3CC


def linked_effect(text):
    entry = 0x151CD3CC
    words = struct.unpack_from(">61I", text, entry-0x15000000)
    seen = set()
    count = 0
    for command, matching, active, mutate, alias, phase, seed in itertools.product(
            (0x17, 0x18, 0x23, 0x44, 0x117, 0x118, 0x123),
            (False, True), (False, True), (False, True), (False, True), (0, 8), (0, 19)):
        if alias and not matching:
            continue
        case = link.Case(command, matching, active, mutate, alias, phase, seed)
        initial, pointer = link.fixture(case)
        expected, calls = link.reference(initial, pointer, case)
        model = link.EventLinkOracle(words, initial, pointer, case).run()
        assert link.external(model.memory) == link.external(expected) and model.calls == calls
        seen.update(model.visits)
        count += 1
    assert set(range(entry, entry+244, 4)) <= seen
    print(count, "event cases, all 61 instructions reached")


def native_effect():
    src = (GAME / "src/game/generated_1FA770.c").read_text()
    first = src.index("typedef struct {\n    u8 *source;\n    s32 identity;")
    types = src[first:src.index("} EffectLinkOwner151CD3CC;", first)+len("} EffectLinkOwner151CD3CC;")]
    first = src.index("void func_151CD3CC(")
    body = src[first:src.index("\n}", first)+2]
    # Reuse the original fixture loop with the installed pointer and byte types.
    fixture = link.native_harness("").split("static EffectLinkOwner151CD3CC owner;", 1)[1]
    fixture = re.sub(r"void \*func_151CD4C0\([^{]+\)",
                     "u8 *func_151CD4C0(const EffectSource151CD4C0 *source, u8 variant, s32 identity, u8 ownerMode, s32 sourceKind)",
                     fixture, count=1)
    fixture = fixture.replace("source != sourceA", "(const void *)source != sourceA")
    program = """
#include <ultra64.h>
#include "cbfd_function_names.h"
typedef struct { s16 x, y, z, width, height; } EffectSource151CD4C0;
u8 *func_151CD4C0(const EffectSource151CD4C0 *, u8, s32, u8, s32);
void func_151CE47C(u8 *);
""" + types + "\n" + body + "\nstatic EffectLinkOwner151CD3CC owner;" + fixture
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "events"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-xc", "-", "-o", exe], cwd=GAME.parent,
                           input=program.encode(), check=True)
            subprocess.run([exe], check=True)
            print(opt, "4096 linked effect cases")


def camera(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    stack, stop, cam, actor = 0x80180000, 0x15001000, 0x100000, 0x110000
    calls = []

    def put(addr, fmt, value):
        cpu.mem_write(addr, struct.pack(">"+fmt, value))

    def get(addr):
        return struct.unpack(">f", cpu.mem_read(addr, 4))[0]

    def smooth(machine, pc, size, arg):
        offset, value, speed, rate = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        assert offset == stack-8 and speed == cam+0x25C
        assert get(offset & 0x1FFFFFFF) == 20
        calls.append(struct.unpack(">ff", struct.pack(">II", value, rate)))
        put(offset & 0x1FFFFFFF, "I", value)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, smooth, begin=0x150495B0, end=0x150495B0)
    put(0xC3671, "B", 0)
    put(cam+0x3D0, "I", actor)
    put(cam+0x354, "f", 50)
    put(cam+0x348, "f", 100)
    put(cam+0x3B4, "f", 12)
    put(cam+0x360, "f", 200)
    put(cam+0x73C, "h", 1)
    count = 0
    for height, skip, stale, reset, water in itertools.product(
            (0, 89, 90, 91, 189, 190, 191), (0, 16), (0, 1), (0, 1), (0, 1)):
        calls.clear()
        put(cam+0x2FC, "f", 70)
        put(cam+0x84, "I", skip)
        put(cam+0x23C, "B", reset)
        put(actor+0x17C, "f", height)
        put(actor+0xAD, "B", water)
        put((stack & 0x1FFFFFFF)-12, "I", stale)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_A0, cam)
        cpu.emu_start(0x1512E140, stop, count=500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        checked = not skip and height > 0
        restricted = checked and 90 < height < 190
        target = height-90 if restricted else 100
        rate = 5 if (restricted if checked else stale) else 12
        assert calls == ([] if reset else [(target, rate)]), (height, skip, stale, reset, calls)
        assert get(cam+0x2FC) == (205 if water else 50+target)
        assert get(cam+0x344) == (5 if water else target)
        count += 1
    print(count, "camera cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    assert link.match.registry_evidence(GAME.parent)["index"] == 30
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    for text, data in (reference, linked):
        check_sites(text, data)
        linked_effect(text)
        camera(text, data)
    native_effect()
    subprocess.run([sys.executable, "-B", "-m", "unittest", "tools.tests.test_game_velocity_sound",
                    "tools.tests.test_game_camera_vertical_offset"], cwd=GAME.parent, check=True)
