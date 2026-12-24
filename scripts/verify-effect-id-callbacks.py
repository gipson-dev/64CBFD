"""Check both effect cleanup chains and all four six-ID flag callbacks."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_A0

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, body
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.experiments.game_owner_radial_height_match import elf_slot_offset

GAME = ROOT / 'conker'
DISPATCH = (0x151479E0, 0x15147A30)
CLEANUP = (0x15196330, 0x151963B4)
FLAGS = (0x151993E4, 0x1519944C, 0x1519BEB8, 0x1519BF20)
TAILS = (0x151478F4, 0x15147928)
IDS = bytes([0, 17, 128, 255, 17, 254])


def word(value):
    return struct.pack('>I', value)


def guest(code, rom):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x80000, 0x70000)
    cpu.mem_map(0x300000, 0x10000)
    cpu.mem_map(0x15140000, 0x60000)
    for entry, blob in code.items():
        cpu.mem_write(entry, blob)
    actor, record, obj, flags, stack, end = (0x300000, 0x301000, 0x302000, 0x303000, 0x30E000, 0x30F000)
    cpu.mem_write(actor+0x20, word(3))
    cpu.mem_write(record, word(obj))
    replacement = 0x304000
    cpu.mem_write(replacement, word(obj+128))
    cpu.mem_write(replacement+0x62, bytes([255]))
    cpu.mem_write(0xA8A9C, IDS)
    for i in range(6):
        cpu.mem_write(0xE0900+4*i, word(flags+32*i))
    for table, offset, target in zip((0x8A2FC, 0x8A34C, 0x8F87C, 0x8F88C, 0x8F8A4, 0x8F8B4),
                                     (0x22EDBC, 0x22EE0C, 0x23433C, 0x23434C, 0x234364, 0x234374),
                                     CLEANUP+FLAGS):
        assert rom[offset:offset+4] == word(target)
        cpu.mem_write(table, word(target))
    first = 0x15140000
    cpu.mem_write(0x8F898, word(first))
    for target in (*TAILS, first):
        cpu.mem_write(target, word(0x03E00008)+word(0))
    calls = []

    def observe(machine, pc, size, data):
        if pc in code or pc in TAILS or pc == first:
            assert machine.reg_read(UC_MIPS_REG_A0) == actor
            calls.append(pc)
        if pc == first:
            machine.mem_write(actor+0x98, word(replacement))
            machine.mem_write(record+0x62, bytes([0]))

    cpu.hook_add(UC_HOOK_CODE, observe)
    count = 0
    for entry in FLAGS+DISPATCH:
        for a, b in ([(255, 255), (255, 0), (0, 255), (0, 0)] if entry in DISPATCH else [(255, 255)]):
            for key in range(256):
                cpu.mem_write(actor+0x98, word(record))
                cpu.mem_write(record+0x65, bytes([a]))
                cpu.mem_write(record+0x62, bytes([b]))
                cpu.mem_write(obj+0x3B, bytes([key]))
                cpu.mem_write(obj+128+0x3B, bytes([255-key]))
                expected = bytearray([0xA5]*192)
                cpu.mem_write(flags, bytes(expected))
                sequence = [entry]
                if entry in DISPATCH:
                    index = DISPATCH.index(entry)
                    sequence.append(CLEANUP[index])
                    if a == 0:
                        sequence.append(first)
                    enabled = a == 0 or b == 0
                    if enabled:
                        sequence.append(FLAGS[1])
                    sequence.append(TAILS[index])
                    result = 1
                else:
                    enabled, result = True, FLAGS.index(entry) % 2
                selected = 255-key if a == 0 else key
                if enabled and selected in IDS:
                    expected[IDS.index(selected)*32+20] = result
                calls.clear()
                cpu.reg_write(UC_MIPS_REG_A0, actor)
                cpu.reg_write(UC_MIPS_REG_SP, stack)
                cpu.reg_write(UC_MIPS_REG_RA, end)
                cpu.emu_start(entry, end, count=500)
                assert calls == sequence and cpu.reg_read(UC_MIPS_REG_SP) == stack
                assert cpu.mem_read(flags, 192) == expected
                count += 1
    print(count, 'guest cases passed', flush=True)


def native(tmp, functions):
    source = r'''
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef void (*Handler)(u8 *);
static Handler D_8008A2F0[20], D_8008A340[20], D_8008F898[1], D_8008F88C[1];
static u8 *D_800E0900[6];
static u8 D_800A8A9C[6] = {0, 17, 128, 255, 17, 254};
static u8 actor[256] __attribute__((aligned(4)));
static u8 record[128] __attribute__((aligned(4)));
static u8 replacement[128] __attribute__((aligned(4)));
static u8 objects[2][64], flags[6][32];
static int tail, calls;
static void func_151478F4(u8 *p) { tail = p == actor ? 1 : -1; }
static void func_15147928(u8 *p) { tail = p == actor ? 2 : -1; }
static void change(u8 *p) {
    *(u8 **)(p+0x98) = replacement;
    record[0x62] = 0;
    calls++;
}
''' + functions + r'''
static int run(void) {
    Handler handlers[] = {func_151993E4, func_1519944C, func_1519BEB8, func_1519BF20,
                          func_151479E0, func_15147A30};
    *(s32 *)(actor+0x20) = 3;
    *(u8 **)record = objects[0];
    *(u8 **)replacement = objects[1];
    replacement[0x62] = 255;
    D_8008A2F0[3] = func_15196330;
    D_8008A340[3] = func_151963B4;
    D_8008F898[0] = change;
    D_8008F88C[0] = func_1519944C;
    for (int i=0; i<6; ++i) D_800E0900[i] = flags[i];
    for (int h=0; h<6; ++h)
    for (int mode=0; mode<(h<4 ? 1 : 4); ++mode)
    for (int id=0; id<256; ++id) {
        tail = calls = 0;
        *(u8 **)(actor+0x98) = record;
        record[0x65] = mode&1 ? 0 : 255;
        record[0x62] = mode&2 ? 0 : 255;
        objects[0][59] = id;
        objects[1][59] = 255-id;
        for (int i=0; i<6; ++i)
            for (int j=0; j<32; ++j) flags[i][j] = 165;
        handlers[h](actor);
        if (tail != (h<4 ? 0 : h-3) || calls != (mode&1)) return 1;
        int selected = mode&1 ? 255-id : id;
        int match = -1;
        if (h<4 || mode)
            for (int i=0; i<6; ++i)
                if (D_800A8A9C[i] == selected) { match=i; break; }
        for (int i=0; i<6; ++i)
            for (int j=0; j<32; ++j)
                if (flags[i][j] != (i==match && j==20 ? (h<4 ? h%2 : 1) : 165)) return 2;
    }
    return 0;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'callbacks.c', tmp / 'callbacks'
    for opt, revision, result in [('-O0', source, 0), ('-O2', source, 0), ('-O3', source, 0),
                                  ('-O2', source.replace('index < 6', 'index < 5'), 2),
                                  ('-O2', source.replace('if (record[0x62]', 'record = (s8 *)replacement; if (record[0x62]'), 2)]:
        path.write_text(revision)
        subprocess.run(native_command(opt)+['-fno-strict-aliasing', path, '-o', exe], check=True, cwd=ROOT)
        actual = subprocess.run([exe]).returncode
        assert actual == result, (opt, actual, result)
    print('Three native profiles passed and two negative controls fired')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {r['function'] for r in csv.DictReader(stream)}
    code, functions = {}, []
    for unit, entries, counts in [('1C2C60', CLEANUP+FLAGS, (33, 33, 26, 27, 26, 27)),
                                  ('174BF0', DISPATCH, (20, 20))]:
        source = (GAME / ('src/game/generated_'+unit+'.c')).read_text()
        obj, _ = compile_owner(ROOT, tmp, source, 'raw'+unit)
        text, symbols, refs = parse_object(obj)
        for entry, count in zip(entries, counts):
            name = f'func_{entry:08X}'
            assert name not in guards
            functions.append(body(source, name))
            i, size = symbols[name]['value'], symbols[name]['size']
            assert size == count*4
            reloc = {k-i: v for k, v in refs.items() if i <= k < i+size}
            data = b''.join(map(word, bound_blob(text[i:i+size], reloc)))
            at = entry - 0x15000000 + 0x2D4B0
            offset = elf_slot_offset(elf, entry, size)
            assert data == rom[at:at+size] == elf[offset:offset+size], name
            code[entry] = data
    guest(code, rom)
    native(tmp, '\n'.join(functions))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
