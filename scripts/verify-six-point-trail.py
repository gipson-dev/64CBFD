"""Check the six-point trail against linked US code and a native SDK32 harness."""
import csv
import shlex
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
                                UC_MIPS_REG_PC, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT/'conker'
ENTRY = 0x150FF474
INTEGER, REAL, EMIT = 0x150ADA20, 0x150ADA68, 0x1513D2F0
HARNESS = """
static int step, index, fail, mask;
u8 D_800A4AA0[4];
static struct17 origin, points[6];
s32 func_150ADA20(void) {
    if (step == 0) { step++; return mask; }
    if (step == 3) { step++; return -1; }
    if (step != 4) fail = 1;
    step = 5;
    return index;
}
f32 func_150ADA68(void) {
    if (step != 1 && step != 2) fail = 2;
    return step++ == 1 ? 0.5f : 0.25f;
}
void *func_1513D2F0(void *data, s32 bank, u8 a, u8 b, u8 c, u8 kind,
                    u8 variant, s32 d, s32 e, s32 f, u8 slot, s32 context) {
    TrailPointRequest *p = data;
    if (step != 5 || index >= 6 || bank != (s32)D_800A4AA0 || a || b || c || d || e || f ||
        kind != 27 || variant != 1 + 2*(index&1) || slot != 255 || context != -7 ||
        p->life != (mask&3)+3 || p->position.unk0 != 12.0f || p->reference.unk8 != (f32)index ||
        p->opacity != 0xffffffffU % 156 + 100 || p->flags != 0x40CC0009 ||
        p->width != 0.5f*11.1f+5.0f || p->height != 0.25f*0.99900007f+2.483f) fail = 3;
    step = 1;
    return (mask & (1 << index++)) ? data : 0;
}
static int run(void) {
    origin.unk0 = 12.0f;
    for (int i = 0; i < 6; i++) points[i].unk8 = i;
    for (mask = 0; mask < 64; mask++) {
        step = index = 0;
        func_150FF474(&origin, points, 255, -7);
        if (fail || index != 6 || step != 1) return 1;
    }
    return 0;
}
"""


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as stream:
        assert not {r['function'] for r in csv.DictReader(stream)} & {
            'func_150FF474', 'func_150FF840', 'func_150FFD84'}
    source = private/'six_point_trail.c' if private else C/'src/game/six_point_trail.c'
    with tempfile.TemporaryDirectory(dir=C/'build') as tmp:
        obj = private/'generated_12C1E0.o' if private else C/'build/src/game/generated_12C1E0.c.o'
        if private:
            raw = Path(str(obj)+'.six_point_trail.compact')
        else:
            dry = subprocess.check_output(['make', '-nB', obj.relative_to(C)], cwd=C, text=True)
            line, = [line for line in dry.splitlines() if line.startswith('../ido/') and 'six_point_trail.c' in line]
            cmd = shlex.split(line.split(' && ')[0])
            raw = Path(tmp)/'trail.o'
            cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
            subprocess.run(cmd, cwd=C, check=True)
        assert sections(raw)['.rodata'][1][:12] == rom[0x246BE4:0x246BF0]
        data, refs = payload(raw, 'func_150FF474')
        final, bindings = payload(obj, 'func_150FF474')
        translated = {i: [(k, 'D_800A2124' if sym == '.rodata' else sym) for k, sym in items]
                      for i, items in refs.items()}
        assert data == final and len(refs) == 14 and list(translated.items()) == list(bindings.items())
        symbols = {sym: int(sym.split('_')[1], 16) for items in bindings.values() for _, sym in items}
        for base in (0x800A2124, 0x800A7FF4, 0x800A7FF8, 0x800A7FFC, 0x800A8000):
            words = bound_blob(final, bindings, {**symbols, 'D_800A2124': base}, elf_order=True)
            if base == 0x800A2124:
                assert struct.pack('>144I', *words) == rom[0x12C924:0x12CB64]
            for i, (hi, lo) in enumerate(((0xE4, 0xE8), (0xEC, 0xF0), (0x104, 0x114))):
                address = ((words[hi//4] & 65535) << 16) + ((words[lo//4] & 65535) ^ 32768) - 32768
                assert address == base + 4*i
        path = Path(tmp)/'test.c'
        path.write_text(source.read_text()+HARNESS+START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', path, '-o', path.with_suffix('')], cwd=ROOT, check=True)
            subprocess.run([path.with_suffix('')], check=True)
    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x400000)
    vm.mem_map(0x15000000, 0x200000)
    origin, points, stack, stop = 0x30000, 0x40000, 0x70000, 0x15000100
    for addr, length in [(ENTRY, 576), (0x150FF840, 812), (0x150FFD84, 1020),
                         (0x800A2124, 12), (0x800A2170, 44)]:
        off = addr - (0x7FE5B540 if addr >= 0x80000000 else 0x15000000-0x2D4B0)
        start = elf_slot_offset(elf, addr, length)
        data = elf[start:start+length]
        assert data == rom[off:off+length]
        vm.mem_write(addr & 0x1fffffff, data)
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)
    for site in (0x150F99FC, 0x150FEFB4, 0x150FF26C):
        assert struct.unpack_from('>I', elf, elf_slot_offset(elf, site, 4))[0] == jal
    vm.mem_write(origin, struct.pack('>3f', 12, 13, 14))
    vm.mem_write(points, struct.pack('>18f', *range(18)))
    for pc in (INTEGER, REAL, EMIT):
        vm.mem_write(pc, struct.pack('>II', 0x03E00008, 0x44820000 if pc == REAL else 0))

    def trace(cpu, pc, size, user):
        if pc not in (INTEGER, REAL, EMIT):
            return
        pos = len(events)
        events.append(pc)
        if not pos:
            assert pc == INTEGER
            cpu.reg_write(UC_MIPS_REG_V0, mask)
            return
        index, step = divmod(pos-1, 5)
        assert pc == (REAL, REAL, INTEGER, INTEGER, EMIT)[step]
        if step < 4:
            cpu.reg_write(UC_MIPS_REG_V0, (0x3F000000, 0x3E800000, 0xFFFFFFFF, index)[step])
            return
        ptr, bank, a, b = (cpu.reg_read(UC_MIPS_REG_A0+i) for i in range(4))
        assert (bank, a, b) == (0x800A4AA0, 0, 0)
        args = struct.unpack('>8I', cpu.mem_read(cpu.reg_read(UC_MIPS_REG_SP)+16, 32))
        assert args == (0, 27, 1+2*(index & 1), 0, 0, 0, 255, 0xFFFFFFF9)
        data = cpu.mem_read(ptr, 77)
        assert struct.unpack_from('>BBHH', data) == (95, 5, 0x2203, 3+(mask & 3))
        assert data[8:20] == bytes(8) + bytes([255])*4
        assert data[20:28] == struct.pack('>2f', 10.55, 2.73275)
        assert data[28:40] == cpu.mem_read(origin, 12)
        assert data[40:52] == cpu.mem_read(points+index*12, 12)
        assert data[52:64] == bytes(12)
        assert struct.unpack_from('>IBBBBIB', data, 64) == (0x40CC0009, 0xFFFFFFFF % 156 + 100, 255, 0, 7, 0, 255)
        cpu.reg_write(UC_MIPS_REG_V0, 0x60000 if mask & (1 << index) else 0)

    vm.hook_add(UC_HOOK_CODE, trace)
    for mask in range(64):
        events = []
        for i, arg in enumerate((origin, points, 255, 0xFFFFFFF9)):
            vm.reg_write(UC_MIPS_REG_A0+i, arg)
        vm.reg_write(UC_MIPS_REG_SP, stack)
        vm.reg_write(UC_MIPS_REG_RA, stop)
        vm.emu_start(ENTRY, stop, count=1500)
        assert vm.reg_read(UC_MIPS_REG_PC) == stop and vm.reg_read(UC_MIPS_REG_SP) == stack
        assert len(events) == 31
    print('All 64 allocation masks passed in MIPS and at three SDK32 optimization levels')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
