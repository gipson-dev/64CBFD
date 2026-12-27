"""Verify the owner event callback against retail and unpatched IDO output."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_11C2B0.c"
ENTRY = 0x150F15F8
SYMBOL = "func_150F15F8"


def compiler(folder):
    obj = f"build/{OWNER}.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f" -o {obj}.compact " in l]
    raw = folder / "raw.o"
    args = shlex.split(line)
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, SYMBOL)
    target, expected = payload(GAME / obj, SYMBOL)
    assert refs == expected and len(refs) == 2 and len(code) == len(target) == 140
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == SYMBOL]
    diff = [(i, x, y) for i, (x, y) in enumerate(zip(struct.unpack(">35I", code),
                                                   struct.unpack(">35I", target))) if x != y]
    assert [i for i, _, _ in diff] == [6, 9, 12, 19, 20, 30]
    assert diff == [(int(r["offset"], 0)//4, int(r["expected"], 0),
                     int(r["replacement"], 0)) for r in rows]
    return code


def guest(code):
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    off = elf_slot_offset(elf, ENTRY, 140)
    pos = ENTRY - 0x15000000 + 0x2D4B0
    retail = rom[pos:pos+140]
    assert elf[off:off+140] == retail
    assert rom[0x22F480:0x22F484] == struct.pack(">I", ENTRY)
    raw = bytearray(code)
    remove, forward = 0x1516972C, 0x15149514
    for helper in (remove, forward):
        jal = struct.pack(">I", 0x0C000000 | (helper >> 2) & 0x3FFFFFF)
        index = retail.index(jal)
        assert raw[index:index+4] == bytes.fromhex("0c000000")
        raw[index:index+4] = jal
    obj, owner, sp, stop = 0x80100000, 0x80120000, 0x801F0000, 0x151FFF00
    for body in (retail, bytes(raw)):
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
        cpu.mem_map(0, 0x200000)
        cpu.mem_map(0x15000000, 0x200000)
        cpu.mem_write(ENTRY, body)
        calls = []
        write, read = cpu.reg_write, cpu.reg_read

        def enter(cpu, pc, size, data):
            args = [read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
            fifth = int.from_bytes(cpu.mem_read((sp-16) & 0x1FFFFFFF, 4), "big")
            calls.append([pc, args[0]] if pc == remove else [pc, *args, fifth])

        for helper in (remove, forward):
            cpu.mem_write(helper, bytes.fromhex("03e0000800000000"))
            cpu.hook_add(UC_HOOK_CODE, enter, begin=helper, end=helper)
        cpu.mem_unmap(0x121000, 0x1000)
        for event in range(256):
            for mode in range(4):
                calls.clear()
                cpu.mem_write(0x100028, struct.pack(">IB", 0x80000001, 255))
                cpu.mem_write(0x120000, struct.pack(">IB", 0x80000000 | (mode & 1),
                                                    255 if mode & 2 else 0))
                # Leave the identity byte unmapped when the word alone matches.
                source = owner if event == 0x43 else 0x60000000
                if event == 0x43 and mode == 1:
                    source = 0x80120FFC
                    cpu.mem_write(0x120FFC, struct.pack(">I", 0x80000001))
                write(reg.UC_MIPS_REG_RA, stop)
                write(reg.UC_MIPS_REG_SP, sp)
                write(reg.UC_MIPS_REG_A0, obj)
                write(reg.UC_MIPS_REG_A1, source)
                write(reg.UC_MIPS_REG_A2, event)
                cpu.emu_start(ENTRY, stop, count=50)
                assert read(reg.UC_MIPS_REG_PC) == stop and read(reg.UC_MIPS_REG_SP) == sp
                if event == 0x43:
                    assert calls == ([[remove, obj]] if mode else [])

                else:
                    assert calls == [[forward, source, event, obj+40, obj+44, obj]]

    print("1024 cases each for retail and raw IDO")


def native(folder):
    src = (GAME / OWNER).read_text()
    start = src.index("void func_150F15F8(")
    body = src[start:src.index("\n}", start)+2]
    code = r"""
#include <ultra64.h>
typedef struct { s32 words[12]; } struct102;
static struct102 object;
static s32 owner[2];
static int calls, eventCode;
void func_1516972C(struct102 *ptr) {
    calls += ptr == &object ? 1 : 100;
}
void func_15149514(s32 src, u8 e, s32 word, s32 identity, s32 obj) {
    calls += src == (s32)owner && e == eventCode && word == (s32)&object.words[10] &&
             identity == (s32)&object.words[11] && obj == (s32)&object ? 2 : 100;
}
""" + body + r"""
static int run(void) {
    object.words[10] = -1;
    ((u8 *)&object)[44] = 255;
    for (eventCode = 0; eventCode < 256; eventCode++) {
        for (int i = 0; i < 4; i++) {
            owner[0] = i & 1 ? -1 : 42;
            ((u8 *)owner)[4] = i & 2 ? 255 : 0;
            calls = 0;
            func_150F15F8((u8 *)&object, (u8 *)owner, eventCode);
            if (calls != (eventCode == 67 ? !!i : 2)) return 1;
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
    for old, new in [("0x43", "0x42"), (" || ", " && "), ("target + 4", "target + 3")]:
        assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("1024 native cases per profile, three negative controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        guest(compiler(Path(tmp)))
        native(Path(tmp))
