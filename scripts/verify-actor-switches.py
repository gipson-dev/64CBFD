"""Compare four Game switch tables and native behavior with the linked MIPS code."""
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
                               UC_MIPS_REG_PC, UC_MIPS_REG_V0)

common = runpy.run_path(str(Path(__file__).with_name('verify-game-switches.py')))
C = common['C']
UNITS = (
    ('scene_sound', 0x1511DD98, 0x800A3218, 54, 117),
    ('pending_action', 0x150636F0, 0x800996D8, 46, 179),
    ('actor_response', 0x1507DF10, 0x8009B884, 6, 53),
    ('impact_response', 0x15137610, 0x800A4650, 115, 139),
)
OWNERS = ('game/generated_142560', 'game/generated_90840', 'game_A9D90', 'game_161520')


def guest(read):
    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x200000)
    vm.mem_map(0x10000000, 0x20000)
    vm.mem_map(0x15000000, 0x200000)
    actor, state, stack, stop = 0x800CC2D0, 0x30000, 0x70000, 0x15000100

    def put(addr, value, length=4):
        vm.mem_write(addr & 0x1FFFFFFF, value.to_bytes(length, 'big'))

    def get(addr, length=4):
        return int.from_bytes(vm.mem_read(addr & 0x1FFFFFFF, length), 'big')

    for _, entry, base, count, words in UNITS:
        vm.mem_write(entry, read(entry, words*4))
        vm.mem_write(base & 0x1FFFFFFF, read(base, count*4))

    # Hash helper order and the scalar arguments used in the native harness.
    args = {0x10010630: (0, 2), 0x10010558: (0, 2), 0x150ADA20: (),
            0x15063628: (), 0x151D57F8: (1,), 0x15063FA0: (1,), 0x1512D2E4: (1,),
            0x15081E78: (2,), 0x10010894: (), 0x150FFCC8: (), 0x150FFD84: (2, 3),
            0x151036B4: (1, 2), 0x151C577C: (3, 6, 7), 0x151C329C: (1, 2),
            0x15136F50: (3, 4, 5)}

    def helper(cpu, pc, size, user):
        nonlocal trace
        for value in [pc] + [cpu.reg_read(UC_MIPS_REG_A0+i) if i < 4 else
                             get(cpu.reg_read(UC_MIPS_REG_SP)+4*i) for i in args[pc]]:
            trace = (trace*33 + value) & 0xFFFFFFFF
        cpu.reg_write(UC_MIPS_REG_V0, variant & 1 if pc == 0x150ADA20 else 0)
        cpu.reg_write(UC_MIPS_REG_PC, cpu.reg_read(UC_MIPS_REG_RA))

    for addr in args:
        vm.hook_add(UC_HOOK_CODE, helper, begin=addr, end=addr)

    def call(index, *values):
        nonlocal trace
        trace = 0
        for i, value in enumerate(values):
            if i < 4:
                vm.reg_write(UC_MIPS_REG_A0+i, value)
            else:
                put(stack+4*i, value)
        vm.reg_write(UC_MIPS_REG_SP, stack)
        vm.reg_write(UC_MIPS_REG_RA, stop)
        vm.emu_start(UNITS[index][1], stop, count=3000)
        assert vm.reg_read(UC_MIPS_REG_PC) == stop and vm.reg_read(UC_MIPS_REG_SP) == stack
        return trace

    trace = 0
    put(actor, 1)
    put(actor+0x31C, state)
    put(actor+0x1D4, state)
    put(actor+0x1CA, 1, 1)
    for variant in range(4):
        for key in range(256):
            put(actor+4, (59, 128, 0, 59)[variant], 1)
            put(0x20054, key, 2)
            yield call(0, 0x20000, actor)
            put(state+0x78, key, 1)
            put(state+0x1B4, 2 if variant < 2 else 15, 1)
            put(state+0x1AA, 0, 2)
            put(state+0xAF, 1, 1)
            yield call(1)
            assert get(state+0x1B4, 1) == 0 and get(0x800D154C) == actor
            yield get(state+0x1AA, 2)
            for off in (0x94, 0x9C, 0x2E4):
                put(actor+off, variant * 0x55555555)
            call(2, actor, key)
            for off in (0x94, 0x9C, 0x2E4):
                yield get(actor+off)
            put(actor+4, key, 1)
            put(actor+0x125, (0, 0, 255, 1)[variant], 1)
            yield call(3, actor, 0, 0, 0, 7, 31)


HARNESS = r"""
struct127 D_800CC2D0[25], *D_800D154C;
u8 D_800C3E78;
s8 D_800CC2B0;
static unsigned trace, variant;
static void log_arg(unsigned n) { trace = trace*33 + n; }
s32 func_150ADA20(void) { log_arg(0x150ADA20); return variant & 1; }
void func_10010630(u16 s, struct127 *a, s32 v, s16 b, u16 c) {
    log_arg(0x10010630); log_arg(s); log_arg(v);
}
void func_10010558(u16 s, struct127 *a, s32 v, s16 b, u16 c, s32 d) {
    log_arg(0x10010558); log_arg(s); log_arg(v);
}
void func_15063628(struct127 *a, f32 r) { log_arg(0x15063628); }
void func_151D57F8(struct127 *a, u8 n) { log_arg(0x151D57F8); log_arg(n); }
void func_15063FA0(struct127 *a, s32 n) { log_arg(0x15063FA0); log_arg(n); }
void func_1512D2E4(u8 *a, s32 n) { log_arg(0x1512D2E4); log_arg(n); }
s32 func_15081E78(u8 *a, void *b, s32 n) { log_arg(0x15081E78); log_arg(n); return 0; }
s32 func_10010894(struct127 *a) { log_arg(0x10010894); return 0; }
s32 func_150FFCC8(struct127 *a, vertex *p, struct17 *d, struct17 *u, struct17 *r) {
    log_arg(0x150FFCC8); return 0;
}
void func_150FFD84(vertex *p, struct17 *d, u8 a, s32 b) {
    log_arg(0x150FFD84); log_arg(a); log_arg(b);
}
void func_151036B4(f32 *p, u8 a, s32 b) { log_arg(0x151036B4); log_arg(a); log_arg(b); }
void func_151C329C(f32 *p, u8 a, s32 b) { log_arg(0x151C329C); log_arg(a); log_arg(b); }
void func_15136F50(f32 *p, f32 *q, f32 *r, u8 a, u8 b, s32 c) {
    log_arg(0x15136F50); log_arg(a); log_arg(b); log_arg(c);
}
void func_151C577C(f32 *p, f32 *q, f32 *r, u8 a, u8 x, u8 y, u8 b, s32 c) {
    log_arg(0x151C577C); log_arg(a); log_arg(b); log_arg(c);
}
static int run(void) {
    /* The pending byte follows the known struct126 prefix. */
    static union { struct126 prefix; u8 bytes[0x1B8]; } state;
    static u16 record[48];
    static u8 ids[] = {59,128,0,59}, flags[] = {0,0,255,1};
    struct127 *a = D_800CC2D0;
    unsigned i=0, k;
    a->interaction_state=1;
    a->unk31C=&state.prefix;
    *(void **)((u8 *)a+0x1D4)=&state;
    ((u8 *)a)[0x1CA]=1;
    for (variant=0; variant<4; variant++) for (k=0; k<256; k++) {
        a->id=ids[variant];
        record[0x54/2]=k;
        trace=0;
        func_1511DD98((u8 *)record,a);
        if (trace!=answers[i++]) return 1;
        state.prefix.unk78=k;
        state.bytes[0x1B4]=variant<2 ? 2 : 15;
        state.prefix.unk1AA=0;
        state.bytes[0xAF]=1;
        trace=0;
        func_150636F0();
        if (trace!=answers[i++] || (u16)state.prefix.unk1AA!=answers[i++] ||
            state.bytes[0x1B4] || D_800D154C!=a) return 2;
        a->unk94=a->unk9C=a->unk2E4=variant*0x55555555u;
        func_1507DF10(a,k);
        if ((unsigned)a->unk94!=answers[i++] || a->unk9C!=answers[i++] ||
            (unsigned)a->unk2E4!=answers[i++]) return 3;
        a->id=k;
        ((u8 *)a)[0x125]=flags[variant];
        trace=0;
        func_15137610((u8 *)a,0,0,0,7,31);
        if (trace!=answers[i++]) return 4;
    }
    return 0;
}
"""


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()

    def read(addr, size):
        pos = common['elf_slot_offset'](elf, addr, size)
        return elf[pos:pos+size]

    ledger = (private/'guards.csv' if private else C/'retail_word_patches.us.csv').read_text()
    for _, entry, *_ in UNITS:
        assert f',func_{entry:08X},' not in ledger
    owners = ['build/src/'+owner+'.c.o' for owner in OWNERS]
    if not private:
        dry = subprocess.check_output(['make', '-nB', *owners], cwd=C, text=True)
    with tempfile.TemporaryDirectory(dir=C/'build') as temp, (C/'conker.us.bin').open('rb') as rom:
        tmp = Path(temp)
        sources = []
        for i, spec in enumerate(UNITS):
            unit = spec[0]
            if private:
                padded = private/(Path(OWNERS[i]).name+'.o')
                raw = Path(str(padded)+'.'+unit+'.compact')
                source = private/(unit+'.c')
            else:
                padded = C/owners[i]
                cmd, = [shlex.split(part) for line in dry.splitlines() for part in line.split(' && ')
                        if part.startswith('../ido/') and '/'+unit+'.c' in part]
                source = C/cmd[-1]
                raw = tmp/(unit+'.o')
                cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
                subprocess.run(cmd, cwd=C, check=True)
            sources.append(source.read_text())
            common['check_object'](raw, padded, spec, read, rom)
        answers = list(guest(read))
        assert len(answers) == 7168
        fixture = 'static const unsigned answers[]={' + ','.join(map(str, answers)) + '};\n'
        test = tmp/'native.c'
        test.write_text(fixture + '\n'.join(sources) + HARNESS + common['START'])
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(common['native_command'](opt)+['-Wno-unused-variable', '-mstackrealign', '-fno-strict-aliasing',
                           test, '-o', tmp/'native'], cwd=C.parent, check=True)
            subprocess.run([tmp/'native'], check=True)
    print('Verified 488 words, 221 table entries and 4096 dispatches per profile')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
