"""Verify the class 53 dispatcher, both switch tables and external call arguments."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.pad_generated_object import parse_object
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, STOP = 0x151604A0, 0x151FFF00
TABLE, REGISTRY = 0x800A6A18, 0x8008B150
RELEASE, SOUND, CALLBACK = 0x1516972C, 0x151618BC, 0x151FFF10
OWNER, CHILD, EVENT, STACK = 0x50000, 0x60000, 0x70000, 0x100000
NAME = "func_151604A0"
OBJ = "build/src/game_18D770.c.o"


def compiler(tmp, rom):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OBJ}.compact " in line]
    raw = tmp / "raw.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 352 and len(refs) == 8
    assert sorted(i for i, v in refs.items() if any(n == ".rodata" for _, n in v)) == [48, 56, 96, 104]
    bound = {i: [(kind, "jtbl_800A6A18_game" if n == ".rodata" else n)
                 for kind, n in entries] for i, entries in refs.items()}
    assert payload(GAME / OBJ, NAME) == (code, bound)
    # Rebase every compiler-generated case destination to the retail function.
    _, symbols, _ = parse_object(raw)
    start = symbols[NAME]["value"]
    relocs = subprocess.check_output(["mips-linux-gnu-objdump", "-r", "-j", ".rodata", raw], text=True)
    offsets = [int(line.split()[0], 16) for line in relocs.splitlines()
               if "R_MIPS_32" in line and line.split()[-1] == ".text"]
    assert offsets == list(range(0, 188, 4))
    pool = tmp / "tables.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", raw, pool], check=True)
    entries = struct.unpack_from(">47I", pool.read_bytes())
    assert all(start <= v < start + len(code) and v % 4 == 0 for v in entries)
    assert tuple(ENTRY + v - start for v in entries) == struct.unpack_from(">47I", rom, 0x24B4D8)


def guest(rom):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    off = elf_slot_offset(elf, ENTRY, 352)
    code = elf[off:off+352]
    assert code == rom[0x18D950:0x18DAB0]
    assert rom[0x230A48:0x230A4C] == struct.pack(">I", ENTRY)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(TABLE & 0x1FFFFFFF, rom[0x24B4D8:0x24B594])
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    calls = []

    def record(machine, pc, size, data):
        calls.append(pc)
        args = [machine.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        if pc == SOUND:
            assert args == [16000, 0, 0, 0]
            ptr, lo, hi = struct.unpack(">III", machine.mem_read(machine.reg_read(reg.UC_MIPS_REG_SP)+16, 12))
            assert (lo, hi) == (500, 1000)
            assert struct.unpack(">fff", machine.mem_read(ptr, 12)) == (-32768., 19., 32767.)
        elif pc == CALLBACK:
            assert args[:3] == [OWNER, EVENT, command]
        else:
            assert args[0] == OWNER

    for pc in (SOUND, RELEASE, CALLBACK):
        cpu.mem_write(pc, bytes.fromhex("03e00008 00000000"))
        cpu.hook_add(UC_HOOK_CODE, record, begin=pc, end=pc)
    for mode in range(4):
        enabled, match = mode & 1, mode & 2
        cpu.mem_write((REGISTRY & 0x1FFFFFFF)+16*4, struct.pack(">I", CALLBACK if enabled else 0))
        cpu.mem_write(EVENT, bytes([16 if match else 17]))
        for command in range(256):
            owner, child = bytearray(52), bytearray(48)
            owner[18] = 16
            owner[20:24] = struct.pack(">I", CHILD)
            child[9] = 99
            child[14:20] = struct.pack(">hhh", -32768, 19, 32767)
            cpu.mem_write(OWNER, bytes(owner))
            cpu.mem_write(CHILD, bytes(child))
            for i, v in enumerate([OWNER, EVENT, 0xABCD0000 | command]):
                cpu.reg_write(reg.UC_MIPS_REG_A0+i, v)
            cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
            cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
            calls.clear()
            cpu.emu_start(ENTRY, STOP, count=150)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
            expected = []
            if command in (23, 24, 28, 31, 34):
                if match:
                    if command in (23, 24, 31):
                        child[9] = int(command == 24)
                    if command == 31:
                        owner[15] = 11
                    if command in (28, 34):
                        expected = [SOUND if command == 28 else RELEASE]
            elif enabled:
                expected = [CALLBACK]
            assert calls == expected and cpu.mem_read(OWNER, 52) == owner and cpu.mem_read(CHILD, 48) == child
    print("47 table entries and 1024 guest cases passed")



def native(tmp):
    source = (GAME / "src/game_18D770.c").read_text()
    start = source.index("void func_151604A0(void *owner, s32 payload, u8 command) {")
    body = source[start:source.index("\n}", start)+2]
    code = """
#include <ultra64.h>
#include "functions.h"
typedef void (*OwnerIdentityCallback)(void *, void *, u8);
OwnerIdentityCallback D_8008B150[256];
static struct225 obj;
static struct226 child;
static u8 tag;
static int calls, result, current;
_Static_assert(__builtin_offsetof(struct225, unk12) == 18, "owner identity");
void func_1516972C(struct102 *p) {
    calls++;
    result = (void *)p == &obj ? 34 : -1;
}
void func_151618BC(u16 a, s16 b, u8 c, s32 d, struct17 *p, s16 lo, s16 hi) {
    calls++;
    result = a == 16000 && !b && !c && !d && lo == 500 && hi == 1000 &&
        p->unk0 == -32768 && p->unk4 == 19 && p->unk8 == 32767 ? 28 : -1;
}
static void receive(void *owner, void *event, u8 cmd) {
    calls++;
    result = owner == &obj && event == &tag && cmd == current ? 1 : -1;
}
""" + body + """
static int run(void) {
    obj.unk12 = 16;
    obj.unk14 = &child;
    child.unkE = -32768;
    child.unk10 = 19;
    child.unk12 = 32767;
    for (int mode = 0; mode < 4; mode++) {
        tag = mode & 2 ? 16 : 17;
        D_8008B150[16] = mode & 1 ? receive : NULL;
        for (int i = 0; i < 256; i++) {
            int expected = mode & 1, value = 99, state = 0;
            current = i;
            calls = result = obj.unkF = 0;
            child.unk9 = 99;
            func_151604A0(&obj, (s32)&tag, i);
            if (i == 23 || i == 24 || i == 28 || i == 31 || i == 34) {
                expected = 0;
                if (mode & 2) {
                    if (i == 28 || i == 34) expected = i;
                    else value = i == 24;
                    if (i == 31) state = 11;
                }
            }
            if (calls != !!expected || result != expected ||
                child.unk9 != value || obj.unkF != state) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = tmp / "dispatch.c", tmp / "dispatch"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [("*event !=", "*event =="), ("unkF = 11", "unkF = 12"),
                     ("callback != NULL", "0")]:
        assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("1024 native cases per profile and three negative controls")


if __name__ == "__main__":
    rom = (GAME / "conker.us.bin").read_bytes()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        compiler(Path(folder), rom)
        guest(rom)
        native(Path(folder))
