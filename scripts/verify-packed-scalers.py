"""Verify the packed signed scalers and their two-field caller."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.experiments.game_owner_radial_height_match import elf_slot_offset

GAME = ROOT / 'conker'
FIRST, SECOND, BOTH = 0x1516F8EC, 0x1516F91C, 0x1516F94C
DATA, END, STACK = 0x300001, 0x310000, 0x31F000


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x300000, 0x20000)
    cpu.mem_map(0x15160000, 0x20000)
    cpu.mem_write(FIRST, code)
    count = 0
    for entry in (FIRST, SECOND, BOTH):
        for factor in (0, 1, 128, *range(220, 262), 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF):
            for x in (-32768, -32767, -257, -256, -1, 0, 1, 255, 256, 32767):
                record = bytearray(range(64))
                struct.pack_into('>hh', record, 38, x, -1-x)
                cpu.mem_write(DATA, bytes(record))
                cpu.reg_write(UC_MIPS_REG_SP, STACK)
                cpu.reg_write(UC_MIPS_REG_RA, END)
                cpu.reg_write(UC_MIPS_REG_A0, DATA)
                cpu.reg_write(UC_MIPS_REG_A1, factor)
                cpu.emu_start(entry, END, count=60)
                for offset, skip in ((38, SECOND), (40, FIRST)):
                    if entry != skip:
                        value, = struct.unpack_from('>h', record, offset)
                        struct.pack_into('>H', record, offset, (value*factor >> 8) & 65535)
                assert cpu.reg_read(UC_MIPS_REG_PC) == END
                assert cpu.reg_read(UC_MIPS_REG_SP) == STACK
                assert cpu.mem_read(DATA, 64) == record
                count += 1
    print(count, 'guest cases passed')


def native(tmp, source):
    harness = r'''
static int run(void) {
    const u32 factors[] = {0,1,128,220,230,251,255,256,257,261,0x7fffffff,0x80000000,0xffffffff};
    u8 r[44] = {0};
    r[37]=99;
    r[42]=88;
    for (unsigned i=0; i<sizeof(factors)/sizeof(*factors); i++)
    for (u32 x=0; x<65536; x++) {
        u32 a=x<32768 ? x : x|0xffff0000U;
        u32 b=~a;
        r[38]=a>>8;
        r[39]=a;
        r[40]=b>>8;
        r[41]=b;
        func_1516F94C(r,factors[i]);
        if ((r[38]*256U+r[39])!=((a*factors[i]>>8)&65535)) return 1;
        if ((r[40]*256U+r[41])!=((b*factors[i]>>8)&65535)) return 2;
        if (r[37]!=99 || r[42]!=88) return 3;
    }
    return 0;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'packed.c', tmp / 'packed'
    for opt, text, expected in [('-O0', source, 0), ('-O2', source, 0), ('-O3', source, 0),
                                ('-O2', source.replace('value >>= 8;', 'value >>= 7;', 1), 1),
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
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    code = b''
    c = 'typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;\n'
    for entry, sites in [(FIRST, [0x19CE10, 0x19DD80, 0x19DE18]),
                         (SECOND, [0x19CE1C, 0x19DDA8, 0x19DE40]),
                         (BOTH, [0x197BFC, 0x19C654, 0x19CE44])]:
        name = f'func_{entry:X}'
        c += body(source, name) + '\n'
        size = 56 if entry == BOTH else 48
        offset = elf_slot_offset(elf, entry, size)
        start = entry - 0x15000000 + 0x2D4B0
        linked = elf[offset:offset+size]
        assert linked == rom[start:start+size]
        jal = struct.pack('>I', 0x0C000000 | ((entry >> 2) & 0x3FFFFFF))
        assert [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal] == sites
        if entry != BOTH:
            i = symbols[name]['value']
            assert name not in guards and symbols[name]['size'] == size
            assert not any(i <= k < i+size for k in refs)
            assert text[i:i+size] == linked
        code += linked
    guest(code)
    native(tmp, c)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
