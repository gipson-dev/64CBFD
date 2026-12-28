"""Test opcode 0x22 through the US dispatcher and in an SDK32 build."""
import csv
from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_HOOK_CODE, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_PC, UC_MIPS_REG_S0

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
SOURCE = "src/game_A28B0.c"
ENTRY = 0x15077404
NAME = "func_15077404"
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command


def native(temp):
    body = re.search(r"^void func_15077404\(void\) \{.*?^}", (GAME / SOURCE).read_text(), re.S | re.M)[0]
    fixture = """#include <ultra64.h>
#include "structs.h"
struct127 actor, *D_800D154C = &actor;
u8 D_800D1890, D_800D1891, D_800D1892, D_800D1893;
s32 D_800BE9E4;
""" + body + r"""
static int run(void) {
    static const s32 scales[] = {0, 1, -1, 2, -100, 0x7fffffff, (-2147483647 - 1)};
    for (u32 i = 0; i < 65536; ++i) {
        D_800D1890 = i ^ 0x55;
        D_800D1891 = i >> 8;
        D_800D1892 = i;
        D_800D1893 = (i % 7) ? 255 : 0;
        D_800BE9E4 = scales[(i / 7) % 7];
        actor.unk246 = i * 31;
        actor.unk249 = i >> 5;
        u32 low = actor.unk249;
        u32 high = D_800D1890;
        if (D_800D1893) {
            s64 delta = ((s64)i - (i >= 32768 ? 65536 : 0)) * D_800BE9E4;
            u32 packed = (delta + (actor.unk246 % 32) * 256 + low) & 65535;
            if (packed >= 32768) packed = 0;
            high = 128 + packed / 256;
            low = packed % 256;
        }
        func_15077404();
        if (actor.unk246 != high || actor.unk249 != low) return 42;
    }
    return 0;
}
void _start(void) {
    int status = run();
    asm volatile("int $0x80"::"a"(1),"b"(status));
    __builtin_unreachable();
}
"""
    exe = temp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        variants = [fixture]
        for old, new in [("0x1F", "0x3F"), ("value < 0", "value > 0"),
                         ("s16 value;", "s32 value;"), ("(u8)D_800D1890", "(u8)D_800D1891")]:
            assert body.count(old) == 1
            variants.append(fixture.replace(old, new))
        for i, text in enumerate(variants):
            subprocess.run([*native_command(opt), "-mstackrealign", "-x", "c", "-", "-o", exe],
                           cwd=ROOT, input=text, text=True, check=True)
            assert subprocess.run([exe], timeout=10).returncode == (42 if i else 0), (opt, i)
    print("SDK32 passed 65536 cases and four controls per profile", flush=True)


def guest(raw):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(address, start, size):
        offset = elf_slot_offset(elf, address, size)
        data = rom[start:start + size]
        assert elf[offset:offset + size] == data
        return data

    slot = linked(0x80086730 + 4 * 0x22, 0x22B278, 4)
    assert slot == struct.pack(">I", ENTRY)
    window = linked(0x1507BD00, 0xA91B0, 116)
    retail = linked(ENTRY, 0xA48B4, 176)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(code) == 172 and len(fitted) == 176 and len(refs) == len(bindings) == 14
    assert refs == {i - (4 if i >= 156 else 0): r for i, r in bindings.items()}
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [row for row in csv.DictReader(f) if row["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [16, 144, 148]
    patched = bytearray(code)
    for row in reversed(rows):
        at = int(row["offset"], 0)
        assert at not in refs and row["omit"] == "false"
        assert struct.unpack_from(">I", code, at)[0] == int(row["expected"], 0)
        struct.pack_into(">I", patched, at, int(row["replacement"], 0))
        if row["insert_after"]:
            patched[at+4:at+4] = struct.pack(">I", int(row["insert_after"], 0))
    assert patched == fitted
    for body, symbols in ((code, refs), (fitted, bindings)):
        data = b"".join(struct.pack(">I", word) for word in bound_blob(body, symbols, elf_order=True))
        if body == fitted:
            assert data == retail
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
        cpu.mem_map(0, 0x200000)
        cpu.mem_map(0x15000000, 0x100000)
        cpu.mem_write(ENTRY, data)
        cpu.mem_write(0x1507BD00, window)
        cpu.mem_write(0x86730 + 4 * 0x22, slot)
        cpu.mem_write(0xD154C, struct.pack(">I", 0x80100000))
        for reg, value in enumerate([0x80100000, *range(0x800D1890, 0x800D1894), 0x80086730]):
            cpu.reg_write(UC_MIPS_REG_S0 + reg, value)
        def stop_dispatcher(machine, pc, size, context):
            machine.emu_stop()

        cpu.hook_add(UC_HOOK_CODE, stop_dispatcher, begin=0x1507BD74, end=0x1507BD74)
        for i in range(4096):
            rate = (0, 1, -1, -32768, 32767, 256, -257, i * 13 - 24000)[i % 8]
            scale = (0, 1, -1, 2, -257, 0x7FFFFFFF, -0x80000000, 32767)[(i >> 3) % 8]
            mode = (0, 1, 128, 255)[(i >> 6) % 4]
            replacement = i & 255
            actor = bytearray(bytes([(i * 37) & 255]) * 0x32C)
            actor[0x249] = (i * 13) & 255
            struct.pack_into(">I", actor, 0x218, 0x80110000)
            cpu.mem_write(0x100000, bytes(actor))
            cpu.mem_write(0x110000, struct.pack(">BBhB", 0x22, replacement, rate, mode))
            cpu.mem_write(0xBE9E4, struct.pack(">i", scale))
            cpu.emu_start(0x1507BD00, 0x1507BD78, count=90)
            assert cpu.reg_read(UC_MIPS_REG_PC) == 0x1507BD74
            struct.pack_into(">I", actor, 0x218, 0x80110005)
            if mode:
                value = ((actor[0x246] & 31) << 8) + actor[0x249] + rate * scale
                value = max(0, ((value + 32768) & 65535) - 32768)
                actor[0x246] = 128 | (value >> 8)
                actor[0x249] = value & 255
            else:
                actor[0x246] = replacement
            assert cpu.mem_read(0x100000, len(actor)) == actor, i
        print(len(body), "bytes passed 4096 dispatcher cases", flush=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        temp = Path(folder)
        native(temp)
        obj = "build/" + SOURCE + ".o"
        plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
        cmd = next(shlex.split(line) for line in plan.splitlines()
                   if "/cc -c " in line and obj + ".compact " in line)
        raw = temp / "raw.o"
        subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
        guest(raw)
