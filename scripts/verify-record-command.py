"""Check the owner-relative record command and its direct caller against the US ROM."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
CALLER = 0x1513BA78
HANDLER = 0x15109064
OTHER = 0x151BA468


def guest(cpu):
    data, end, stack = 0x300000, 0x301000, 0x301800
    cpu.mem_map(data, 0x2000)
    regular = itertools.product(range(256), (0, 1, 2, 255), (0, 4, 128), (0, 1, 255), (None,))
    overlaps = itertools.product((29,), (1,), (0, 128), (0,), (0x10, 0x14, 0x18, 0x1C))
    count = 0
    for cmd, kind, offset, flag, alias in itertools.chain(regular, overlaps):
        buf = bytearray(range(256))*4
        sub = 0xF8 + offset
        packet = 768 if alias is None else sub + alias
        buf[0x48] = kind
        struct.pack_into('>i', buf, 0x50, offset)
        buf[sub+0x20] = flag
        buf[packet:packet+9] = bytes.fromhex('81234567FF00AA55D1')
        cpu.mem_write(data, bytes(buf))
        for register, value in [(reg.UC_MIPS_REG_A0, data), (reg.UC_MIPS_REG_A1, data+packet),
                                (reg.UC_MIPS_REG_A2, cmd | 0xAB000000),
                                (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, end)]:
            cpu.reg_write(register, value)
        if kind == 1 and cmd == 29:
            # Retail reads each field after the preceding write, even for aliases.
            buf[sub+20:sub+24] = buf[packet:packet+4]
            buf[sub+24] = buf[packet+8]
            buf[sub+28:sub+32] = buf[packet+4:packet+8]
        if kind == 1 and cmd == 30:
            buf[sub+32] = int(flag == 0)
        stop = OTHER if kind == 2 else end
        cpu.emu_start(CALLER, stop, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        if kind == 2:
            assert cpu.reg_read(reg.UC_MIPS_REG_A2) == cmd
            cpu.emu_start(cpu.reg_read(reg.UC_MIPS_REG_RA), end, count=20)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.mem_read(data, len(buf)) == buf, (cmd, kind, offset, flag, alias)
        count += 1
    print(count, 'MIPS caller cases passed')


def native(tmp, sources):
    unit, exe = tmp / 'record.c', tmp / 'record'
    headers = (GAME / 'include/structs.h').read_text()
    pos = headers.index('} struct132;')
    code = 'typedef unsigned char u8; typedef int s32;\n'
    code += headers[headers.rindex('typedef struct', 0, pos):pos+len('} struct132;')]
    code += '\nstatic int called;\nvoid func_151BA468(struct132 *p, s32 event, u8 cmd) { ++called; }\n'
    for entry in (HANDLER, CALLER):
        source = sources[entry]
        if entry == HANDLER:
            typedef = source.index('typedef u8 OwnerBytes135D00')
            code += source[typedef:source.index(';', typedef)+1] + '\n'
        start = source.rindex(f'void func_{entry:X}(')
        code += source[start:source.index('\n}', start)+2] + '\n'
    code += """
static int run(void) {
    static union { struct132 header; u8 bytes[512]; } owner;
    static s32 packet[] = {0x12345678, -1, 255};
    int cmd, kind, offset, flag;
    for (cmd = 0; cmd < 256; ++cmd)
    for (kind = 0; kind < 4; ++kind)
    for (offset = 0; offset <= 128; offset += 64)
    for (flag = 0; flag < 256; ++flag) {
        u8 *sub = owner.bytes + offset + 0xF8;
        int copy = kind == 1 && cmd == 29;
        owner.header.unk48 = kind;
        *(s32 *)(owner.bytes+0x50) = offset;
        *(s32 *)(sub+20) = *(s32 *)(sub+28) = 0;
        sub[24] = 0;
        sub[32] = flag;
        called = 0;
        func_1513BA78(&owner.header, (s32)packet, cmd);
        if (called != (kind == 2)) return 1;
        if (*(s32 *)(sub+20) != (copy ? packet[0] : 0)) return 2;
        if (*(s32 *)(sub+28) != (copy ? packet[1] : 0)) return 3;
        if (sub[24] != (copy ? 255 : 0)) return 4;
        if (sub[32] != (kind == 1 && cmd == 30 ? !flag : flag)) return 5;
    }
    return 0;
}
"""
    unit.write_text(code + START.replace(
        'void _start', '__attribute__((force_align_arg_pointer)) void _start'))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), '-fno-strict-aliasing', unit, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '786432 native caller cases passed')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    sources = {HANDLER: (GAME / 'src/game/generated_135D00.c').read_text(),
               CALLER: (GAME / 'src/game_168A90.c').read_text()}
    assert 'void func_15109064(struct132 *, s32, u8);' in sources[CALLER]
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x15000000, 0x200000)
    for entry, words in [(CALLER, 23), (HANDLER, 30)]:
        name = f'func_{entry:X}'
        assert name not in guards
        obj, _ = compile_owner(ROOT, tmp, sources[entry], name)
        text, symbols, refs = parse_object(obj)
        size = words*4
        i = symbols[name]['value']
        assert symbols[name]['size'] == size
        relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
        assert relocs == ({0x34: [('R_MIPS_26', 'func_15109064')],
                           0x44: [('R_MIPS_26', 'func_151BA468')]} if entry == CALLER else {})
        code = struct.pack(f'>{words}I', *bound_blob(text[i:i+size], relocs))
        at = elf_slot_offset(elf, entry, size)
        start = entry - 0x15000000 + 0x2D4B0
        assert code == elf[at:at+size] == rom[start:start+size]
        cpu.mem_write(entry, code)
    assert rom.count(struct.pack('>I', HANDLER)) == 0
    assert rom.count(struct.pack('>I', 0x0C000000 | ((HANDLER >> 2) & 0x3FFFFFF))) == 1
    guest(cpu)
    native(tmp, sources)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
