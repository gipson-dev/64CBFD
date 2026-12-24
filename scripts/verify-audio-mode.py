"""Check Init packed audio mode transitions against US code and SDK32 C."""
import csv
import shlex
import subprocess
from pathlib import Path
import struct
from itertools import product
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

GAME = ROOT / 'conker'
NAME = 'func_1000C350'
ENTRY = 0x1000C350
TABLE = 0x8002B2AC


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
    source = sources / 'init_B1B0.c'
    obj = tmp / 'owner.o'
    dry = subprocess.check_output(['make', '-nB', 'build/src/init_B1B0.c.o'],
                                  cwd=GAME, text=True, stderr=subprocess.DEVNULL)
    commands = dry.replace('\\\n', ' ').splitlines()
    pre = tmp / 'pre.c'
    # IDO truncates output paths at spaces. Pass only paths relative to conker.
    src = str(source.resolve().relative_to(GAME))
    out = str(obj.relative_to(GAME))
    paths = {'src/init_B1B0.c': src, 'build/src/init_B1B0.c': str(pre.relative_to(GAME)),
             'build/src/init_B1B0.c.o.compact': out}
    for i, line in enumerate(commands[:3]):
        args = [paths.get(x, x) for x in shlex.split(line.split(' > ')[0])]
        assert (out if i else src) in args
        if any(' ' in p for p in paths.values()):
            raise ValueError('IDO paths must be space-free')
        if i == 0:
            pre.write_bytes(subprocess.check_output(args, cwd=GAME))
        else:
            subprocess.run(args, cwd=GAME, check=True, stderr=subprocess.PIPE)
    code = struct.pack('>120I', *bound_blob(*payload(obj, NAME), symbols))
    off = elf_slot_offset(elf, ENTRY, 480)
    assert code == elf[off:off+480] == rom[0xC350:0xC530]
    assert code[300:304] == bytes.fromhex('51420027')
    off = elf_slot_offset(elf, TABLE, 16)
    assert elf[off:off+16] == rom[0x2B2AC:0x2B2BC]
    assert struct.unpack_from('>I', elf, off)[0] == symbols[NAME] == ENTRY
    rows = list(product((0, 3, 127, 128, 129, 130, 255, 0x12348081, -1),
                        (0, 255), (0, 1, 2), (0, 3, 6), (28, 29), (-1, 0, 1, 2, 127)))
    guest(code, rows)
    text = source.read_text()
    i = text.index('s32 func_1000C350(s32 arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4) {')
    native(tmp, text[i:text.index('\n}', i)+2], rows)
    print('120 words, callback entry,', len(rows), 'cases per build and controls passed')


SET, SOUND, CHANGE, CLEAR, MASK = 0x1000886C, 0x1000E40C, 0x15178EFC, 0x10008F24, 0x10008790
ARITY = {SET: 3, SOUND: 2, CHANGE: 1, CLEAR: 1, MASK: 4}


def model(state, channel, enabled, kind, level, mode):
    if not state & 128:
        if enabled == 1 and kind == 3:
            calls = [(SOUND, 35, 250), (CHANGE, 2)]
        elif enabled == 1 and kind == 6:
            calls = [(SET, channel, 30, 1), (SET, channel, 1, 64), (CHANGE, 2)]
        else:
            calls = [] if enabled == 1 else [(SET, channel, 30, 1), (SET, channel, 1, 1)]
            calls.append((SOUND, 35, 25000))
        return state | 128, calls
    if level != 29:
        return state, [(CLEAR, channel)]
    if mode == state & 127:
        return state, []
    pairs = {1: [(30, 0), (1, 64)], 2: [(24, 255), (6, 0), (1, 1)]}
    return mode | 128, [(MASK, channel, mask, value, 0) for mask, value in pairs.get(mode, [])]


def guest(code, rows):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x10000000, 0x20000)
    cpu.mem_map(0x15178000, 0x1000)
    cpu.mem_write(ENTRY, code)
    stack = 0x300000

    def hook(machine, address, size, unused):
        args = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(ARITY[address])]
        calls.append((address, *args))

    for address in ARITY:
        cpu.mem_write(address, bytes.fromhex('03e0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    for row in rows:
        state, channel, enabled, kind, level, mode = row
        result, expected = model(*row)
        calls = []
        cpu.mem_write(0xC35EA, bytes([enabled]))
        cpu.mem_write(0xC35E8, bytes([kind]))
        cpu.mem_write(0xBE9F0, struct.pack('>i', level))
        cpu.mem_write(0x41F08, struct.pack('>i', mode))
        for i, val in enumerate((state, channel, 0x3F800000, 0x40000000)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, val & 0xFFFFFFFF)
        cpu.mem_write(stack+16, bytes.fromhex('40400000'))
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, ENTRY+512)
        cpu.reg_write(reg.UC_MIPS_REG_S0, 0x13579BDF)
        cpu.emu_start(ENTRY, ENTRY+512, count=160)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == ENTRY+512
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 0x13579BDF
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == result & 0xFFFFFFFF, row
        assert calls == expected, (row, calls, expected)


def native(tmp, body, rows):
    header = """
typedef int s32;
typedef float f32;
typedef unsigned char u8;
s32 D_800BE9F0, D_80041F08, bad, *cursor;
u8 D_800C35EA, D_800C35E8;
void ck(int v) { if (*cursor++ != v) bad=1; }
void func_1000886C(u8 a,int b,u8 c) { ck(0x1000886C); ck(a); ck(b); ck(c); }
void func_1000E40C(int a,int b) { ck(0x1000E40C); ck(a); ck(b); }
int func_15178EFC(int a) { ck(0x15178EFC); ck(a); return 7; }
void func_10008F24(u8 a) { ck(0x10008F24); ck(a); }
void func_10008790(u8 a,int b,u8 c,int d) { ck(0x10008790); ck(a); ck(b); ck(c); ck(d); }
"""
    vectors = []
    for row in rows:
        result, calls = model(*row)
        data = [*row, result, *(n for call in calls for n in call), -1]
        vectors.append('{' + ','.join(map(str, data)) + '}')
    main = 'int cases[][24] = {' + ','.join(vectors) + '};' + """
void _start(void) {
    for (int i=0; i<sizeof(cases)/sizeof(cases[0]); i++) {
        int *r=cases[i];
        D_800C35EA=r[2]; D_800C35E8=r[3]; D_800BE9F0=r[4]; D_80041F08=r[5];
        cursor=r+7;
        if (func_1000C350(r[0],r[1],1,2,3)!=r[6] || *cursor!=-1) bad=1;
    }
    asm volatile("int $0x80"::"a"(1),"b"(bad));
    __builtin_unreachable();
}
"""
    for opt in ('-O0', '-O2', '-O3'):
        for old, new in [('', ''), ('0x7F', '0x3F'), ('0x1D', '0x1C')]:
            path = tmp / 'audio.c'
            path.write_text(header + body.replace(old, new) + main)
            exe = tmp / 'audio'
            subprocess.run(['gcc', '-m32', opt, '-nostdlib', '-static', '-fno-pie',
                            '-fno-stack-protector', '-ffreestanding', path, '-o', exe], check=True)
            assert subprocess.run([exe]).returncode == int(bool(old))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src', GAME / 'retail_word_patches.us.csv')
