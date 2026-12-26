"""Check the recovered debugger frame and compare the raw and retail loops."""
from collections import Counter
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_HOOK_MEM_WRITE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x16000B14
NAME = "func_16000B14"
DRAW, INPUT = 0x16005000, 0x16005010
CACHE = 0x10024F10


def images(tmp):
    obj = "build/src/debugger/debugger.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "loop.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, linked_refs = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 1144 and len(refs) == 61 and len(linked_refs) == 61
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        offsets = [int(row[2], 0) for row in csv.reader(stream) if row[1] == NAME]
    assert len(offsets) == 15
    assert sorted(offsets) == [i for i in range(0, 1144, 4)
                               if refs.get(i) != linked_refs.get(i) or code[i:i+4] != fitted[i:i+4]]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    words = bound_blob(code, refs, symbols)
    # Both flag stores now come directly from C, with the retail bindings.
    assert Counter(binding for entries in linked_refs.values() for binding in entries) == Counter(
        binding for entries in refs.values() for binding in entries)
    for hi, lo in ((0x278, 0x27C), (0x2A4, 0x2A8)):
        assert linked_refs[hi] == [("R_MIPS_HI16", "D_160038A4")]
        assert linked_refs[lo] == [("R_MIPS_LO16", "D_160038A4")]
    # Preserve both table addresses, including the 32-word end addend.
    for offset, addend in ((0x12C, 128), (0x130, 0)):
        assert linked_refs[offset] == [("R_MIPS_LO16", "D_160039AC")]
        assert struct.unpack_from(">H", fitted, offset + 2)[0] == addend
    linked = bound_blob(fitted, linked_refs, symbols)
    assert offsets == [4 * i for i, (x, y) in enumerate(zip(words, linked)) if x != y]
    # Only the saved registers and page-pair setup still require guards.
    assert all(0x90 <= offset <= 0x124 for offset in offsets)
    at = elf_slot_offset(elf, ENTRY, 1144)
    assert elf[at:at+1144] == struct.pack(">286I", *linked) == rom[0x256394:0x25680C]
    at = elf_slot_offset(elf, 0x10008070, 4)
    assert elf[at:at+4] == rom[0x8070:0x8074] == bytes.fromhex("0d8002c5")
    assert words[0] == 0x27BDFFB0 and words[-1] == 0x27BD0050
    assert words[11] == 0xAFA40050 and words[17] == 0xAFAE0040
    for i in (0, 11, 15, 17, 50, 250, 285):
        assert i*4 not in offsets
    return struct.pack(">286I", *words), struct.pack(">286I", *linked)


def simulate(code, gate, pc, cause, valid, stick, same_buffer, status):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x16000000, 0x6000)
    cpu.mem_map(CACHE & ~4095, 4096)
    cpu.mem_write(ENTRY, code)
    trace = []
    flag_writes = []

    def record_flag(machine, access, address, size, value, user):
        assert size == 1
        flag_writes.append(value)

    cpu.hook_add(UC_HOOK_MEM_WRITE, record_flag, begin=0x160038A4, end=0x160038A4)
    states = iter([0, 3, 4])

    def store(addr, value):
        cpu.mem_write(addr, struct.pack(">I", value))

    def callback(machine, addr, size, user):
        trace.append(addr)
        assert machine.reg_read(reg.UC_MIPS_REG_SP) == 0x70000 - 80
        if addr == INPUT:
            machine.reg_write(reg.UC_MIPS_REG_V0, next(states))
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (DRAW, INPUT, CACHE, 0x16003650, 0x16001678, 0x16001700, 0x16001830):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=addr, end=addr)
    cpu.mem_write(0x2AC5C, bytes([int(gate == 1)]))
    store(0x2AAE8, 0 if gate == 2 else 0x80350000)
    store(0x2AAEC, 0x80360000)
    store(0x2BDE0, 0x40000)
    store(0x40004, 0x80360000 if same_buffer else 0x80350000)
    store(0x3C8E0, status)
    store(0x31AE0 + 0x11C, 0x150AD770)
    store(0x31AE0 + 0x120, 32)
    store(0x5011C, pc)
    store(0x50120, cause)
    store(0x160039AC, pc & ~0x1FFF)
    store(0x1600392C if pc & 4096 else 0x160038AC, 2 * valid)
    store(0x16003AF8, DRAW)
    store(0x16003B08, INPUT)
    cpu.mem_write(0x160036F0, struct.pack(">Hbb", 0x8000, stick, -stick))
    cpu.reg_write(reg.UC_MIPS_REG_A0, 0x50000)
    cpu.reg_write(reg.UC_MIPS_REG_SP, 0x70000)
    cpu.reg_write(reg.UC_MIPS_REG_RA, 0x60000)
    cpu.emu_start(ENTRY, 0x60000, count=3000)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x60000
    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x70000
    retry = pc >> 24 == 0x15 and not valid
    alternate = status >> 24 == 0x0C
    if alternate:
        pc, cause = 0x150AD770, 32
    advance = not retry and cause == 32 and pc != 0x150AD770
    assert cpu.reg_read(reg.UC_MIPS_REG_V0) == int(not gate and (retry or advance))
    expected_flags = [0, 1] if cause == 32 and pc == 0x150AD770 else [0]
    assert flag_writes == ([] if gate else expected_flags)
    if not gate:
        # The CPU stores the KSEG0 pointer. Unicorn maps its physical backing above.
        context = 0x80031AE0 if alternate else 0x50000
        assert cpu.mem_read(0x1600389C, 4) == struct.pack(">I", context)
        assert cpu.mem_read(0x16003888, 1)[0] == same_buffer
    assert trace.count(INPUT) == (0 if gate else 3)
    assert trace.count(0x16001678) == (0 if gate else 1)
    return (trace, cpu.mem_read(0x31AE0, 0x124), cpu.mem_read(0x160036F0, 0x430),
            cpu.mem_read(0x50000, 0x124), cpu.mem_read(0x2AAE8, 8))


def guest(tmp):
    raw, retail = images(tmp)
    pcs = (0x10001000, 0x150AD770, 0x15001000, 0x15002000, 0x15000FFC, 0x15FFFFFC)
    for case in itertools.product(range(3), pcs,
                                  (0, 32), (0, 1), (-51, -50, 50, 51), (0, 1),
                                  (0, 0x0CFFFFFF, 0x8CFFFFFF)):
        assert simulate(raw, *case) == simulate(retail, *case)
    print("1728 raw and retail debugger cases passed")


DRIVER = r"""
#include <ultra64.h>
@types
static struct118 D_80031AE0, *D_1600389C;
static struct263 D_160036F0;
static s32 D_8002AAE8[2], D_8002BDE0[2], D_8003C8E8[4], D_8003C8E0;
static s32 D_160038AC[32], D_1600392C[32], D_160039AC[32], D_160039E8, D_16003A68;
static s32 D_16003AF0, D_16003890, D_16003894, D_16003898;
static u8 D_8002AC5C, D_16003888, D_160038A4, D_16003AF4;
static int draws, polls, resets;
static void draw(void) { draws++; }
static s32 input(void) { return ++polls == 1 ? 0 : polls == 2 ? 3 : 4; }
static void (*D_16003AF8[])(void) = {draw};
static s32 (*D_16003B08[])(void) = {input};
static void func_16001678(void) { resets++; }
static void func_16003650(void) {}
static void func_16001700(void) {}
static void func_16001830(struct263 *pad) {}
static void func_150AD770(void) {}
void osWritebackDCacheAll(void) {}
@body
static int run(void) {
    struct118 ctx = {0};
    int slot, odd, valid, cause, same;
    D_8002AAE8[0] = D_8002AAE8[1] = 1;
    for (slot = 0; slot < 32; slot++) for (odd = 0; odd <= 1; odd++)
    for (valid = 0; valid <= 1; valid++) for (cause = 0; cause <= 32; cause += 32)
    for (same = 0; same <= 1; same++) {
        int pc = 0x15000000 + (slot << 13) + (odd << 12) + (same ? 0xFFC : 0);
        D_8002BDE0[1] = same;
        ctx.unk11C = pc;
        ctx.unk120 = cause;
        ctx.unk10 = ctx.unk12 = 7;
        D_160039AC[slot] = pc & ~0x1FFF;
        D_160038AC[slot] = (odd ? !valid : valid) * 2;
        D_1600392C[slot] = (odd ? valid : !valid) * 2;
        D_8003C8E8[0] = D_160038AC[15];
        D_8003C8E8[1] = D_1600392C[15];
        draws = polls = resets = 0;
        if (func_16000B14(&ctx) != (!valid || cause == 32)) return 1;
        if (ctx.unk11C != pc + (valid && cause ? 4 : 0)) return 1;
        if (ctx.unk10 != (valid ? 7 : 4) || ctx.unk12 != (valid ? 7 : 0)) return 1;
        if (D_16003888 != same) return 1;
        if (draws != 2 || polls != 3 || resets != 1) return 1;
    }
    return 0;
}
"""


def native(tmp):
    src = (GAME / "src/debugger/debugger.c").read_text()
    start = src.index("s32 " + NAME + "(")
    body = src[start:src.index("\n}", start)+2]
    header = (GAME / "include/structs.h").read_text()
    types = []
    for name in ("struct118", "struct263"):
        end = header.index("} " + name + ";") + len(name) + 3
        types.append(header[header.rindex("typedef struct {", 0, end):end])
    driver = DRIVER.replace("@types", "\n".join(types))
    path, exe = tmp / "test.c", tmp / "test"
    controls = (body.replace("pageBase & 0x1000", "pageBase & 0x800"),
                body.replace("unk11C += 4", "unk11C += 8"),
                body.replace("activeBuffer = D_8002BDE0[1]", "activeBuffer = D_8002BDE0[0]"),
                body.replace("address & ~0xFFF", "address & ~0x7FF"))
    assert len(set((body, *controls))) == 5
    for variant in (body, *controls):
        path.write_text(driver.replace("@body", variant) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print("512 SDK32 cases and four negative controls at O0/O2/O3 passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        native(Path(tmp))
        guest(Path(tmp))
