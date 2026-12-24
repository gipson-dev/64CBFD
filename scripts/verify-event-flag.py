"""Check the identity-gated event flag and its direct caller against the US ROM."""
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
CALLER = 0x151A9024
HANDLER = 0x151A931C


def guest(cpu):
    data, end, stack = 0x300000, 0x301000, 0x301800
    cpu.mem_map(data, 0x2000)
    cases = itertools.product(range(256), (0, 1, 2, 255), (0, 255), (0x54, 0xAB))
    count = 0
    for command, enabled, identity, flags in cases:
        buf = bytearray(range(256))*2
        buf[0x28], buf[0x4C], buf[0x80], buf[256] = flags, enabled, 255, identity
        cpu.mem_write(data, bytes(buf))
        for register, value in [(reg.UC_MIPS_REG_A0, data), (reg.UC_MIPS_REG_A1, data+256),
                                (reg.UC_MIPS_REG_A2, command | 0xAB000000),
                                (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, end)]:
            cpu.reg_write(register, value)
        if enabled == 1 and identity == 255:
            if command == 0x17:
                buf[0x28] |= 1
            elif command == 0x18:
                buf[0x28] &= 254
        cpu.emu_start(CALLER, end, count=64)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.mem_read(data, len(buf)) == buf, (command, enabled, identity, flags)
        count += 1
    print(count, 'MIPS caller cases passed')


def native(tmp, source):
    unit, exe = tmp / 'flag.c', tmp / 'flag'
    code = 'typedef unsigned char u8; typedef int s32;\n'
    for entry in (HANDLER, CALLER):
        start = source.rindex(f'void func_{entry:X}(')
        code += source[start:source.index('\n}', start)+2] + '\n'
    code += """
static int run(void) {
    static u8 owner[256];
    int cmd, flags, enabled, match;
    for (cmd = 0; cmd < 256; ++cmd)
    for (flags = 0; flags < 256; ++flags)
    for (enabled = 0; enabled < 3; ++enabled)
    for (match = 0; match < 2; ++match) {
        u8 event = match ? 255 : 0;
        int expected = flags;
        owner[0x28] = flags;
        owner[0x4C] = enabled;
        owner[0x80] = 255;
        func_151A9024(owner, (s32)&event, cmd);
        if (enabled == 1 && match) {
            if (cmd == 23) expected |= 1;
            if (cmd == 24) expected &= 254;
        }
        if (owner[0x28] != expected) return 1;
    }
    return 0;
}
"""
    unit.write_text(code + START.replace(
        'void _start', '__attribute__((force_align_arg_pointer)) void _start'))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), unit, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '393216 native caller cases passed')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    source = (GAME / 'src/game/generated_1D4E00.c').read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    obj, _ = compile_owner(ROOT, tmp, source, 'func_151A931C')
    text, symbols, refs = parse_object(obj)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x151A9000, 0x1000)
    for entry, words in [(CALLER, 15), (HANDLER, 29)]:
        name = f'func_{entry:X}'
        assert name not in guards
        size = words*4
        i = symbols[name]['value']
        assert symbols[name]['size'] == size
        relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
        assert relocs == ({0x24: [('R_MIPS_26', 'func_151A931C')]} if entry == CALLER else {})
        code = struct.pack(f'>{words}I', *bound_blob(text[i:i+size], relocs))
        at = elf_slot_offset(elf, entry, size)
        start = entry - 0x15000000 + 0x2D4B0
        assert code == elf[at:at+size] == rom[start:start+size]
        cpu.mem_write(entry, code)
    assert rom.count(struct.pack('>I', HANDLER)) == 0
    assert rom.count(struct.pack('>I', 0x0C000000 | ((HANDLER >> 2) & 0x3FFFFFF))) == 1
    guest(cpu)
    native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
