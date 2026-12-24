"""Verify two separated IDO constant pools and the impact emitter's hit paths."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import shlex
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
                                UC_MIPS_REG_PC, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT/'conker'
HARNESS = """
ImpactTable D_800AA718, D_800AA73C;
f32 D_800AA7E0, D_800AA7E4, D_800AA7E8, D_800AA7EC, D_800AA7F0;
f32 D_800AA7F8, D_800AA7FC, D_800AA800, D_800AA804, D_800AA808;
static int mask, calls, fail;
void func_15055A2C(s32 a,f32 x,f32 y,f32 z,s32 b) { calls++; }
#define EFFECT(name, bit) void name(ImpactVector *v,u8 slot,s32 ctx) { calls += bit; }
EFFECT(func_151C05A4, 2)
EFFECT(func_151C05F0, 4)
EFFECT(func_151C04F8, 8)
EFFECT(func_151BBEE4, 16)
EFFECT(func_151C0644, 512)
s32 func_150AC9C0(f32 x,f32 y,f32 z,f32 dx,f32 dy,f32 dz,s32 a,void *r,
                  f32 *px,f32 *py,f32 *pz,f32 *w,s32 *surface,s32 b,f32 c) {
    calls += 32;
    if (dx!=3 || dy!=4 || dz!=5) fail=1;
    *px=7; *py=8; *pz=9; *surface=42;
    *(ImpactRotation *)r=(ImpactRotation){{0}};
    return mask & 2;
}
u8 func_15145C90(s32 surface) { calls+=64; return mask & 4; }
void func_151BBFBC(ImpactRotation *r,ImpactVector *p,u8 slot,s32 ctx) { calls+=128; }
s32 func_15144E80(s16 *r,f32 *a,f32 *b,f32 *normal) {
    calls+=256;
    ((ImpactVector *)normal)->y=(mask & 16) ? -1 : 1;
    return mask & 8;
}
void func_1514FBFC(ImpactBurst *p,u8 slot,s32 ctx) {
    calls+=1024;
    if (p->direction.x!=-3 || p->position.z!=9 || p->count!=4 || slot!=255 || ctx!=-7) fail=2;
}
void func_15151D6C(ImpactSpread *p,ImpactTable *a,ImpactTable *b,s32 n,u8 slot,s32 ctx) {
    calls+=2048;
    if (p->field38!=0.0200000014f || p->field3C!=p->field38 || p->count!=6 ||
        p->direction.z!=-5 || p->position.x!=7 || n!=9 || slot!=255 || ctx!=-7) fail=3;
}
static int run(void) {
    ImpactVector start={1,2,3}, end={4,6,8};
    for (mask=0; mask<32; mask++) {
        calls=0;
        func_151BB61C(mask&1,&start,&end,255,-7);
        int expected=(mask&1) ? 63 : 0;
        if ((mask&3)==3) expected+=64+256+1024+2048+((mask&4)?128:0)+((mask&24)==24?512:0);
        if (fail || calls!=expected) return 1;
    }
    return 0;
}
"""


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    with tempfile.TemporaryDirectory(dir=C/'build') as temp:
        tmp = Path(temp)
        for unit, file, name, address, size in [
            ('11C2B0', 'ring_motion', 'func_150EFB80', 0x800A1828, 8),
            ('1E73B0', 'impact_spread', 'func_151BB61C', 0x800AA7F4, 4),
        ]:
            obj = private/f'generated_{unit}.o' if private else C/f'build/src/game/generated_{unit}.c.o'
            if private:
                raw = Path(str(obj)+'.'+file+'.compact')
            else:
                dry = subprocess.check_output(['make', '-nB', obj.relative_to(C)], cwd=C, text=True)
                line, = [x for x in dry.splitlines() if x.startswith('../ido/') and file+'.c' in x]
                cmd = shlex.split(line.split(' && ')[0])
                raw = tmp/(file+'.o')
                cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
                subprocess.run(cmd, cwd=C, check=True)
            base = f'D_{address:08X}'
            data, refs = payload(raw, name)
            text, bindings = payload(obj, name)
            translated = {i: [(k, base if s == '.rodata' else s) for k, s in items]
                          for i, items in refs.items()}
            assert text == data and list(translated.items()) == list(bindings.items())
            off = address-0x7FE5B540
            at = elf_slot_offset(elf, address, size)
            assert sections(raw)['.rodata'][1][:size] == elf[at:at+size] == rom[off:off+size]
        src = private/'impact_spread.c' if private else C/'src/game/impact_spread.c'
        test = tmp/'native.c'
        test.write_text(src.read_text()+HARNESS+START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-I', private or C/'include', '-Wno-unused-parameter',
                           '-mstackrealign', test, '-o', tmp/'native'], cwd=ROOT, check=True)
            subprocess.run([tmp/'native'], check=True)

    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x400000)
    vm.mem_map(0x15000000, 0x200000)
    entry, stack, stop = 0x151BB61C, 0x70000, 0x15000100
    for addr, length in ((entry, 1152), (0x800AA718, 72), (0x800AA7E0, 44)):
        at = elf_slot_offset(elf, addr, length)
        vm.mem_write(addr & 0x1FFFFFFF, elf[at:at+length])
    helpers = [0x15055A2C, 0x151C05A4, 0x151C05F0, 0x151C04F8, 0x151BBEE4, 0x150AC9C0,
               0x15145C90, 0x151BBFBC, 0x15144E80, 0x151C0644, 0x1514FBFC, 0x15151D6C]
    for pc in helpers:
        vm.mem_write(pc, struct.pack('>II', 0x03E00008, 0))

    def trace(cpu, pc, size, user):
        if pc not in helpers:
            return
        index = helpers.index(pc)
        events.append(index)
        a, b, c, d = [cpu.reg_read(UC_MIPS_REG_A0+i) for i in range(4)]
        sp = cpu.reg_read(UC_MIPS_REG_SP)
        if index == 5:
            args = struct.unpack('>11I', cpu.mem_read(sp+16, 44))
            cpu.mem_write(args[3], bytes(18))
            for ptr, value in zip(args[4:7], (7, 8, 9)):
                cpu.mem_write(ptr, struct.pack('>f', value))
            cpu.mem_write(args[8], struct.pack('>I', 42))
            cpu.reg_write(UC_MIPS_REG_V0, mask & 2)
        elif index == 6:
            assert a == 42
            cpu.reg_write(UC_MIPS_REG_V0, mask & 4)
        elif index == 8:
            cpu.mem_write(d+4, struct.pack('>f', -1 if mask & 16 else 1))
            cpu.reg_write(UC_MIPS_REG_V0, mask & 8)
        elif index == 10:
            assert (b, c) == (255, 0xFFFFFFF9)
            assert cpu.mem_read(a, 12) == struct.pack('>3f', -3, -4, -5)
        elif index == 11:
            assert d == 9 and cpu.mem_read(sp+16, 8) == struct.pack('>II', 255, 0xFFFFFFF9)
            assert cpu.mem_read(a+56, 8) == bytes.fromhex('3ca3d70b'*2)
            assert cpu.mem_read(a+8, 24) == struct.pack('>6f', 7, 8, 9, -3, -4, -5)

    vm.hook_add(UC_HOOK_CODE, trace)
    vm.mem_write(0x30000, struct.pack('>6f', 1, 2, 3, 4, 6, 8))
    for mask in range(32):
        events = []
        vm.mem_write(stack+16, struct.pack('>i', -7))
        for i, arg in enumerate((mask & 1, 0x30000, 0x3000C, 255)):
            vm.reg_write(UC_MIPS_REG_A0+i, arg)
        vm.reg_write(UC_MIPS_REG_SP, stack)
        vm.reg_write(UC_MIPS_REG_RA, stop)
        vm.emu_start(entry, stop, count=500)
        expected = list(range(6)) if mask & 1 else []
        if mask & 3 == 3:
            expected += [6] + ([7] if mask & 4 else []) + [8] + ([9] if mask & 24 == 24 else []) + [10, 11]
        assert events == expected and vm.reg_read(UC_MIPS_REG_PC) == stop
        assert vm.reg_read(UC_MIPS_REG_SP) == stack
    print('Both pools and 32 impact combinations verified in MIPS and three SDK32 profiles')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
