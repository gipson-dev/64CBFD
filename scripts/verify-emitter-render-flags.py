"""Check five IDO particle emitters, their call sites and sequenced flag draws."""
import csv
import itertools
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.patch_generated_slice_ld import load_game_data_layout
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

# Unit, entry, instruction count, relocations, fixed flags, integer and float draws
CASES = [
    ('12FDD0', 0x15103254, 118, 6, 0x84C201, 3, 0),
    ('11C2B0', 0x150F0BEC, 151, 17, 0x4C000, 2, 3),
    ('1368C0', 0x15109848, 246, 21, 0xC205, 3, 2),
    ('1EF500', 0x151C329C, 271, 17, 0xC201, 5, 1),
    ('1EF500', 0x151C36D8, 269, 17, 0xC201, 5, 1),
]
ROM = (GAME / 'conker.us.bin').read_bytes()
ELF = (GAME / 'build/conker.us.elf').read_bytes()
SYMS = {n: r[1] for _, n, r, _ in symbol_rows(ELF) if n}
DATA, BASE, _, _ = load_game_data_layout(GAME)


def checked(offset, size):
    address = offset - DATA + BASE if offset >= DATA else offset - 0x2D4B0 + 0x15000000
    at = elf_slot_offset(ELF, address, size)
    data = ROM[offset:offset+size]
    assert data == ELF[at:at+size]
    return data


def images(tmp, case):
    unit, entry, count, sites, *_ = case
    owner = 'src/game/generated_' + unit + '.c'
    name = 'func_%08X' % entry
    target = 'build/' + owner + '.o'
    obj = tmp / (unit + '.o')
    if not obj.exists():
        plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
        cmd = next(shlex.split(line) for line in plan.splitlines()
                   if '/cc -c ' in line and ' -o ' + target + '.compact ' in line)
        subprocess.run(cmd[:-2] + [obj, owner], cwd=GAME, check=True)
    raw, refs = payload(obj, name)
    assert SYMS[name] == entry and len(raw) == 4 * count and len(refs) == sites
    assert (raw, refs) == payload(GAME / target, name)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == name for row in csv.DictReader(stream))
    code = struct.pack('>%dI' % count, *bound_blob(raw, refs, SYMS))
    assert code == checked(entry - 0x15000000 + 0x2D4B0, len(code))
    if entry == 0x15109848:
        assert checked(0x22D724, 4) == struct.pack('>I', entry)
    else:
        sites = {0x15103254: (0x111458, 0x1301E4, 0x1EE590, 0x209BE8),
                 0x150F0BEC: (0x9EC30,), 0x151C329C: (0x111C98,), 0x151C36D8: (0xF1D24,)}
        for pos in sites[entry]:
            assert checked(pos, 4) == struct.pack('>I', 0x0C000000 | ((entry >> 2) & 0x3FFFFFF))
    return code, refs, (GAME / owner).read_text()

def native(tmp, case, source):
    # Retain the owner types and the complete function under test.
    source = re.sub(r'^\w+ [*]?(func_[\dA-F]+)\([^;{}]*\)\s*\{.*?^\}',
                    lambda m: m[0] if m[1] == 'func_%08X' % case[1] else '', source, flags=re.M | re.S)
    unit, entry, _, _, mask, draws, floats = case
    call, stubs = {
        '12FDD0': ('static vertex pos; TARGET(16, 171, 2.5f, &pos, 4, 255, 7);',
                   's32 D_80088BD0[4] = {1, 2, 3, 4};'),
        '11C2B0': ('''static struct127 owner;
            owner.unique_id = 93;
            TARGET(&owner);
            if (success && output[0xA8] == 0 && output[0xA9] == 0 &&
                output[0xAA] == 0 && output[0xAB] == 0) failed = 1;''',
                   '''EffectRayVector D_800A5480;
f32 D_800A1860, D_800A1864, D_800A1868, D_800A186C;
void *memcpy(void *dst, const void *src, u32 n) {
    for (u32 i = 0; i < n; i++) ((u8 *)dst)[i] = ((const u8 *)src)[i];
    return dst;
}'''),
        '1368C0': ('''u8 effect[16] = {0}; OwnerEffectVector1368C0 p = {0};
            effect[12] = 255; effect[1] = 7;
            TARGET(effect, &p, &p, &p, &p, &p);''',
                   '''f32 D_800A2634, D_800A2638, D_800A263C, D_800A2640;
f32 D_800A2644, D_800A2648, D_800A264C;'''),
        '1EF500': ('struct17 point = {0}; TARGET(&point, 255, 7);',
                   '''f32 D_800AAA44, D_800AAA48, D_800AAA4C, D_800AAA50;
f32 D_800AAA54, D_800AAA58, D_800AAA5C, D_800AAA60;
struct225 *func_151602C0(Header *a, Header2 *b, s32 c, s32 d, s32 e, s32 f,
                          u8 g, u8 h, s32 i, u8 j, s32 k) {
    failed |= j != 255 || k != 7;
    tails++;
    return 0;
}'''),
    }[unit]
    if unit in ('1368C0', '1EF500'):
        stubs += '''
void func_15152B38(CompositeEffectInput *p, u8 channel, s32 context) {
    failed |= channel != 255 || context != 7;
    bursts++;
}'''
    if unit in ('12FDD0', '1368C0'):
        factory = 'void *func_15130374(void *p, u8 count, s32 mode, u8 ch, s32 ctx)'
    else:
        typ = 'ImpactParticle' if unit == '1EF500' else 'void'
        factory = 'void *func_15130280(' + typ + ' *p, u8 count, void *owner, s32 mode, u8 ch, s32 ctx)'
    harness = '''
static u8 output[256];
static int failed, draws, floats, submits, bursts, tails, pair, success;
s32 func_150ADA20(void) {
    int i = draws++;
    return i == FIRST ? (pair & 1) : i == FIRST + 1 ? (pair >> 1) : 3;
}
f32 func_150ADA68(void) { floats++; return 0.25f; }
STUBS
FACTORY {
    u32 flags;
    __builtin_memcpy(&flags, (u8 *)p + 0x58, 4);
    failed |= flags != (MASK | ((u32)pair << 6)) || count != 1 || ch != 255 ||
              mode != MODE || ctx != CONTEXT;
    submits++;
    return success ? output : 0;
}
static int run(void) {
    for (pair = 0; pair < 4; pair++) {
        for (success = 0; success < 2; success++) {
            draws = floats = submits = bursts = tails = 0;
            CALL
            if (failed || submits != 1 || draws != DRAWS || floats != FLOATS ||
                bursts != BURSTS || tails != TAILS) return 1;
        }
    }
    return 0;
}
'''
    for key, value in dict(STUBS=stubs, FACTORY=factory, MASK=hex(mask), CALL=call,
                           FIRST=int(unit != '11C2B0'), MODE=20 if unit == '11C2B0' else 0,
                           CONTEXT=1 if unit == '11C2B0' else 7, TARGET='func_%08X' % entry,
                           DRAWS=draws, FLOATS=floats, BURSTS=int(unit in ('1368C0', '1EF500')),
                           TAILS=int(unit == '1EF500')).items():
        harness = harness.replace(key, str(value))
    path, exe = tmp / 'native.c', tmp / 'native'
    # Swap only the random flag bits in the tested function.
    start = source.rindex('void func_%08X(' % entry)
    stop = source.index('\n}', start)
    part = source[start:stop]
    swapped = part.replace('? 0x40 :', '? TEMP :').replace('? 0x80 :', '? 0x40 :').replace('? TEMP :', '? 0x80 :')
    assert swapped != part
    control = source[:start] + swapped + source[stop:]
    path.write_text(source + '\n' + harness + START)
    for opt in ('-O0', '-O2', '-O3'):
        args = native_command(opt) + ['-ffunction-sections', '-fdata-sections',
            '-Wl,--gc-sections', '-fno-builtin', '-mstackrealign', path, '-o', exe]
        subprocess.run(args, check=True, cwd=GAME.parent)
        subprocess.run([exe], check=True, timeout=5)
    path.write_text(control + '\n' + harness + START)
    subprocess.run(args, check=True, cwd=GAME.parent)
    assert subprocess.run([exe], timeout=5).returncode == 1

def guest(case, code, refs):
    unit, entry, _, _, mask, draws, floats = case
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(entry, code)
    calls = {}
    for [(kind, symbol)] in refs.values():
        address = SYMS[symbol]
        if kind == 'R_MIPS_26':
            calls[address] = symbol
            cpu.mem_write(address, bytes.fromhex('03e0000800000000'))
        elif kind == 'R_MIPS_HI16':
            length = {'D_80088BD0': 16, 'D_800A5480': 12}.get(symbol, 4)
            cpu.mem_write(address & 0x1fffffff, checked(DATA + address - BASE, length))

    sp, end, point, output = 0x80300000, 0x151FF000, 0x80100000, 0x80110000
    args = {'12FDD0': [16, 171, 0x40200000, point, 4, 255, 7],
            '11C2B0': [point],
            '1368C0': [point] + [point + 128] * 5,
            '1EF500': [point, 255, 7]}[unit]
    if unit == '1368C0':
        cpu.mem_write(0x100001, b'\x07')
        cpu.mem_write(0x10000C, b'\xff')

    def hook(m, pc, size, data):
        name = calls.get(pc)
        if not name:
            return
        trace.append(name)
        values = [m.reg_read(r) for r in range(reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A3 + 1)]
        stack = m.reg_read(reg.UC_MIPS_REG_SP) & 0x1fffffff
        values.extend(struct.unpack('>7I', m.mem_read(stack + 16, 28)))
        packet = values[0] & 0x1fffffff
        result = 0
        if name == 'func_150ADA20':
            result = stream.pop(0)
        elif name == 'func_150ADA68':
            m.reg_write(reg.UC_MIPS_REG_F0, 0x3E800000)
        elif name in ('func_15130280', 'func_15130374'):
            assert values[1:3] == [1, 0]
            if name == 'func_15130280':
                assert values[3:6] == ([20, 255, 1] if unit == '11C2B0' else [0, 255, 7])
            else:
                assert values[3:5] == [255, 7]
            flags = int.from_bytes(m.mem_read(packet + 0x58, 4), 'big')
            assert flags == mask | (pair << 6), (unit, flags, pair)
            packets.append(bytes(m.mem_read(packet, 112)))
            result = output if success else 0
        elif name == 'func_15152B38':
            assert values[1:3] == [255, 7]
        elif name == 'func_151602C0':
            assert values[9:11] == [255, 7]
        elif name == 'memcpy':
            assert success and values[0] == output + 0xA8 and values[2] == 20
            m.mem_write(packet, bytes(m.mem_read(values[1] & 0x1fffffff, 20)))
            result = values[0]
        else:
            raise AssertionError(name)
        m.reg_write(reg.UC_MIPS_REG_V0, result)

    cpu.hook_add(UC_HOOK_CODE, hook)
    for success, seed in itertools.product((0, 1), (0, 3, 0xFFFFFFFF)):
        baseline = []
        for pair in range(4):
            trace, packets = [], []
            stream = [seed] * draws
            first = int(unit != '11C2B0')
            stream[first:first+2] = [pair & 1, pair >> 1]
            cpu.mem_write(0x2FF000, b'\xA5' * 4096)
            cpu.mem_write(0x110000, bytes(256))
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_RA, end)
            for i, arg in enumerate(args):
                if i < 4:
                    cpu.reg_write(reg.UC_MIPS_REG_A0 + i, arg)
                else:
                    cpu.mem_write(0x300000 + i*4, struct.pack('>I', arg))
            cpu.emu_start(entry, end, count=1200)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert not stream and len(packets) == 1 and trace.count('func_150ADA68') == floats
            assert trace.count('func_15152B38') == int(unit in ('1EF500', '1368C0'))
            assert trace.count('func_151602C0') == int(unit == '1EF500')
            assert trace.count('memcpy') == int(unit == '11C2B0' and success)
            observed = (trace, packets[0][:0x58], packets[0][0x5C:])
            if not pair:
                baseline.append(observed)
            assert observed == baseline[0]

if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        for case in CASES:
            code, refs, source = images(tmp, case)
            guest(case, code, refs)
            native(tmp, case, source)
            print(f'{case[1]:08X} verified {case[2]} words, 24 guest and 8 native cases per profile')
