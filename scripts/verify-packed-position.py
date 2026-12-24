"""Check signed 16.8 position updates at all five direct Game calls."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.experiments.game_owner_radial_height_match import elf_slot_offset

GAME = ROOT / 'conker'
ENTRY, DATA, STACK, DELTA = 0x1516F864, 0x300000, 0x31F000, 0xBE9E4
SITES = [0x197B98, 0x19C608, 0x19CF10, 0x19D29C, 0x19DD4C]


def guest(rom, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(DATA, 0x20000)
    cpu.mem_map(0xB0000, 0x10000)
    cpu.mem_map(0x15160000, 0x20000)
    cpu.mem_write(ENTRY, code)
    count = 0
    for site in SITES:
        pc = site + 0x15000000 - 0x2D4B0
        cpu.mem_write(pc, rom[site:site+8])
        for delta in (0, 1, 2, 3, 255, 256, 65537, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF):
            cpu.mem_write(DELTA, struct.pack('>I', delta))
            for pos in (-8388608, -257, -1, 0, 1, 255, 256, 8388607):
                for speed in (-32768, -257, -256, -1, 0, 1, 255, 32767):
                    record = bytearray(range(64))
                    struct.pack_into('>hh', record, 38, speed, ~speed)
                    struct.pack_into('>h', record, 14, pos >> 8)
                    struct.pack_into('>h', record, 18, ~pos >> 8)
                    record[42:44] = bytes([pos & 255, ~pos & 255])
                    cpu.mem_write(DATA, bytes(record))
                    cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
                    cpu.reg_write(reg.UC_MIPS_REG_S0, DATA)
                    cpu.reg_write(reg.UC_MIPS_REG_A0, 0 if site == SITES[-1] else DATA)
                    cpu.reg_write(reg.UC_MIPS_REG_T1, 0x1234)
                    cpu.reg_write(reg.UC_MIPS_REG_A2, 0x4321)
                    cpu.emu_start(pc, pc+8, count=45)
                    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == pc+8
                    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
                    assert cpu.reg_read(reg.UC_MIPS_REG_S0) == DATA
                    if site == SITES[0]:
                        struct.pack_into('>H', record, 24, 0x1234)
                    for high, low, original, velocity in [(14, 42, pos, speed), (18, 43, ~pos, ~speed)]:
                        value = (original + velocity * delta) % (1 << 24)
                        struct.pack_into('>H', record, high, value >> 8)
                        record[low] = value & 255
                    assert cpu.mem_read(DATA, 64) == record
                    count += 1
    print(count, 'guest cases passed')


def native(tmp, source):
    harness = r'''
static int run(void) {
    const u32 steps[] = {0, 1, 3, 255, 256, 65537, 0x7fffffff, 0x80000000, 0xffffffff};
    union { s16 align[32]; u8 bytes[64]; } data = {0};
    u8 *r = data.bytes;
    for (unsigned i=0; i<sizeof(steps)/sizeof(*steps); i++)
    for (u32 x=0; x<65536; x++) {
        D_800BE9E4 = steps[i];
        u32 v = x < 32768 ? x : x | 0xffff0000U;
        u32 pos = x * 0x10203U;
        r[38]=x>>8;
        r[39]=x;
        r[40]=~r[38];
        r[41]=~r[39];
        data.align[7]=pos>>8;
        data.align[9]=~pos>>8;
        r[42]=pos;
        r[43]=~pos;
        func_1516F864(r);
        u32 a = pos + v*steps[i], b = ~pos + (~v)*steps[i];
        if ((u16)data.align[7]!=(u16)(a>>8) || r[42]!=(u8)a) return 1;
        if ((u16)data.align[9]!=(u16)(b>>8) || r[43]!=(u8)b) return 2;
    }
    return 0;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'motion.c', tmp / 'motion'
    for opt, text, expected in [('-O0', source, 0), ('-O2', source, 0), ('-O3', source, 0),
                                ('-O2', source.replace('first >> 8', 'first >> 7'), 1),
                                ('-O2', source.replace('+= record[0x29]', '+= record[0x27]'), 2)]:
        path.write_text(text + '\n' + harness)
        subprocess.run(native_command(opt)+[path, '-o', exe], cwd=ROOT, check=True)
        result = subprocess.run([exe]).returncode
        assert result == expected, (opt, result, expected)
    print('Three native profiles and two negative controls passed')


def verify(tmp):
    source = (GAME / 'src/game/generated_19A8B0.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    name = 'func_1516F864'
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == name for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    i, size = symbols[name]['value'], symbols[name]['size']
    assert size == 136
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    assert relocs == {0: [('R_MIPS_HI16', 'D_800BE9E4')], 4: [('R_MIPS_LO16', 'D_800BE9E4')]}
    code = struct.pack('>34I', *bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, ENTRY, size)
    assert code == rom[0x19CD14:0x19CD9C] == elf[offset:offset+size]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    assert [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal] == SITES
    guest(rom, code)
    types = 'typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16;'
    native(tmp, types+'typedef int s32; typedef unsigned int u32; s32 D_800BE9E4;\n'+body(source, name))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
