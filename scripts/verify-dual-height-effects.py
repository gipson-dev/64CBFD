"""Check the dual effect constructor's raw schedule, dependencies and live rereads."""
from collections import Counter
from itertools import product
from pathlib import Path
import csv
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ENTRY = 0x151D69B4
NAME = "func_151D69B4"
SOURCE = "src/game/generated_203E20.c"
OBJ = "build/" + SOURCE + ".o"
HEIGHT, LOCAL, BAND = 0x1504715C, 0x15153F18, 0x15150178


def band_registers(stream):
    # Two counts and source Z use t6,t7,t8 before the final argument setup.
    # Pin both ends of each lifetime and retain the original relocation data.
    normalized = list(stream)
    for i, old, new in (
        (78, 0x240E000F, 0x240F000F), (96, 0xA7AE003C, 0xA7AF003C),
        (79, 0x240F0006, 0x24180006), (98, 0xA7AF003E, 0xA7B8003E),
        (107, 0x86180014, 0x860E0014), (110, 0x44989000, 0x448E9000),
    ):
        assert stream[i] == (old, ())
        normalized[i] = (new, ())
    return normalized


def dependencies(sites, labels=None):
    """Compare reaching definitions, final registers and distinct stack writes."""
    regs, stores, uses = {}, {}, Counter()
    # Follow actual registers. Only the instruction labels use retail names.
    if labels is None:
        labels = sites
    assert len(labels) == len(sites)
    for (word, refs), (label, bindings) in zip(sites, labels):
        assert refs == bindings
        op, rs, rt, fs, fd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31, word >> 6 & 31
        reads, dest = [rs], rt
        if op == 15:  # lui
            reads = []
        elif op == 17:
            if rs == 4:  # mtc1
                reads, dest = [rt], fs+32
            else:
                assert rs == 20 and word & 63 == 32  # cvt.s.w
                reads, dest = [fs+32], fd+32
        elif op == 49:  # lwc1
            dest = rt+32
        elif op in (40, 41, 43, 57):
            assert rs == 29
            dest = None
            reads.append(rt+32 if op == 57 else rt)
            start = word & 65535
            for offset in range(start, start+{40: 1, 41: 2, 43: 4, 57: 4}[op]):
                assert offset not in stores
                stores[offset] = label
        else:
            assert op in (9, 33)  # addiu, lh
        inputs = tuple(regs.get(r, r) for r in reads)
        node = (label, refs, inputs)
        uses[node] += 1
        if dest is not None:
            regs[dest] = node
    return regs, stores, uses


def images(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(l) for l in plan.splitlines() if l.endswith(" "+SOURCE) and "/cc -c " in l]
    raw = tmp / "dual.o"
    subprocess.run(cmd[:-2]+[raw, SOURCE], cwd=GAME, check=True)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    syms = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}

    def checked(addr, n):
        pos = elf_slot_offset(elf, addr, n)
        off = addr - 0x14FD2B50
        assert elf[pos:pos+n] == rom[off:off+n]
        return elf[pos:pos+n]

    assert checked(0x1511A294, 4) == struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    bound, streams = [], []
    for path in (raw, GAME / OBJ):
        code, refs = payload(path, NAME)
        assert len(code) == 584 and len(refs) == 17
        bound.append(struct.pack(">146I", *bound_blob(code, refs, syms)))
        streams.append([(w, tuple(refs.get(i*4, []))) for i, w in enumerate(struct.unpack(">146I", code))])
    assert bound[1] == checked(ENTRY, 584)
    a, b = streams
    assert a[:76] == b[:76] and a[134:] == b[134:]
    normalized = band_registers(a)
    assert Counter(normalized) == Counter(b)
    for stream in (a, b):
        assert [w & 65535 for w, _ in stream[76:134] if w >> 26 == 33] == [16, 18, 20]
    assert dependencies(a[76:134], normalized[76:134]) == dependencies(b[76:134])
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [r for r in csv.DictReader(f) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [4*i for i in range(146) if a[i] != b[i]]
    assert len(rows) == 45 and all(not r["insert_after"] and r["omit"] == "false" for r in rows)
    assert all(a[i] == b[i] for i in (76, 77, 83, 116, *range(121, 129), 133))
    for row in rows:
        index = int(row["offset"], 0) // 4
        for field, stream in (("expected", a), ("replacement", b)):
            word, bindings = stream[index]
            assert int(row[field], 0) == word
            assert row[field+"_relocations"] == ("+".join(k+":"+v for k, v in bindings) or "-")
    return bound


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    stop, source, actor = 0x151FFF00, 0x30000, 0x60000
    total = 0
    for phase, mutate, x, y, z in product([0, 8], range(4), *([[-32768, -1, 0, 32767]]*3)):
        stack = 0x100000 + phase
        sp = stack-224
        cpu.mem_write(sp, b"\xa5"*224)
        cpu.mem_write(source+16, struct.pack(">hhh", x, y, z))
        cpu.mem_write(0xAB25C, struct.pack(">7f", *range(1, 8)))
        for regid, value in [(reg.UC_MIPS_REG_A0, source), (reg.UC_MIPS_REG_A1, actor),
                             (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, stop)]:
            cpu.reg_write(regid, value)
        pc = ENTRY
        for target in (HEIGHT, LOCAL, BAND, stop):
            cpu.emu_start(pc, target, count=150)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == target
            if target == stop:
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
                break
            pc = cpu.reg_read(reg.UC_MIPS_REG_RA)
            args = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
            if target == HEIGHT:
                assert args[:2] == [sp+188, actor]
                cpu.mem_write(sp+188, bytes(range(36)))
                continue
            base = sp + (112 if target == LOCAL else 40)
            assert args == [base, base+8, sp+188, 255]
            assert cpu.mem_read(sp+16, 4) == struct.pack(">I", 1)
            assert cpu.mem_read(sp+188, 36) == bytes(range(36))
            if target == LOCAL:
                expected = struct.pack(">4h3f6f8hB", 0, 255, -43, 32, x, y, z, 1, 2, 3, 4, 17, 3.5,
                                       3, 3, 3, 2, 40, 20, 155, 100, 9)
                expected += b"\xa5"*3 + struct.pack(">f2hi", 5, 16, 15, 0)
                if mutate & 1:
                    x, y, z = 25, -57, 19
                    cpu.mem_write(source+16, struct.pack(">hhh", x, y, z))
                if mutate & 2:
                    cpu.mem_write(0xAB270, struct.pack(">2f", 99, 101))
            else:
                values = (99, 101) if mutate & 2 else (6, 7)
                expected = struct.pack(">4h3f2h2f2h2f2B", 0, 255, -64, 12, x, y, z,
                                       15, 6, 10, 6, 60, 45, *values, 200, 55)
                expected += b"\xa5"*2 + struct.pack(">2f2B", 44, 88, 1, 9)
                expected += b"\xa5"*2 + struct.pack(">fB", 1, 0) + b"\xa5"*3 + struct.pack(">f", 1)
            assert cpu.mem_read(base, len(expected)) == expected
        total += 1
    return total


HARNESS = r"""
f32 D_800AB25C=1, D_800AB260=2, D_800AB264=3, D_800AB268=4, D_800AB26C=5;
f32 D_800AB270, D_800AB274;
static EffectPosition151D69B4 source;
static int phase, failed, change, saved, value;

void func_1504715C(HeightResult71820 *height, HeightActor71820 *actor) {
    failed |= phase++ != 0 || actor != (HeightActor71820 *)&source;
    height->height = 7;
    saved = (s32)height;
}
void func_15153F18(void *a, void *b, s32 height, u32 channel, s32 extra) {
    LocalizedEffect151D69B4 *s = b;
    failed |= phase++ != 1 || saved != height || channel != 255 || extra != 1 ||
              ((EffectAngles151D69B4 *)a)->secondBase != -43 || s->position[0] != value ||
              s->position[1] != 42 || s->position[2] != -20 || s->opaqueChance != 5;
    if (change & 1) source.position[0] = 13;
    if (change & 2) D_800AB270 = 92;
}
void func_15150178(void *a, void *b, s32 height, u8 channel, s32 extra) {
    BandEffect151D69B4 *s = b;
    failed |= phase++ != 2 || saved != height || ((HeightResult71820 *)height)->height != 7 ||
              channel != 255 || extra != 1 || ((EffectAngles151D69B4 *)a)->secondBase != -64 ||
              s->position[0] != ((change & 1) ? 13 : value) || s->position[1] != 42 ||
              s->position[2] != -20 || s->valueBase1C != ((change & 2) ? 92 : 6) ||
              s->valueRange20 != 7 || s->alphaBase != 200 || s->chance3C != 1;
}
static int run(void) {
    for (change=0; change<4; change++) for (int i=0; i<256; i++) {
        phase = 0;
        value = i*257-32768;
        source.position[0] = value;
        source.position[1] = 42;
        source.position[2] = -20;
        D_800AB270 = 6;
        D_800AB274 = 7;
        func_151D69B4(&source, (HeightActor71820 *)&source);
        if (failed || phase != 3) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    start = text.index("typedef struct HeightActor71820")
    end = text.index("\n}", text.index("void func_151D69B4("))
    src = '#include "game/angular_trail.h"\n#include "game/height_result_71820.h"\n' + text[start:end+2]
    path, exe = tmp/"check.c", tmp/"check"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("= 200;", "= 201;"),
                         ("band.settings.position[0] = source->", "band.settings.position[0] = localized.settings.")]:
            assert old in src
            path.write_text(src.replace(old, new) + HARNESS + START)
            subprocess.run(native_command(opt)+["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
    print("1024 native cases and two mutations per profile passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        for name, code in zip(("raw", "linked"), images(tmp)):
            print(name, guest(code), "MIPS cases passed")
        native(tmp)
