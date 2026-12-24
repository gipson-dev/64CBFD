"""Check the four event 0x2D handlers against their US slots and record layouts."""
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
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
# Entry, registry file offset, selected word, identity byte, slot bytes
UNITS = {
    '1368C0': [(0x1510A870, 0x22F400, 0x28, 0x2C, 92),
               (0x1510A8CC, 0x22F408, 0x28, 0x2C, 100)],
    '1B74A0': [(0x1518A360, 0x22EB18, 0x188, 0x18D, 96)],
    '10EF60': [(0x150E2FC0, 0x2301C0, 0xDC, 0xDA, 96)],
}


def guest(entry, code, word, identity):
    data, stack, end = 0x300000, 0x301800, 0x301000
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(data, 0x2000)
    cpu.mem_map(entry & ~4095, 8192)
    cpu.mem_write(entry, code)
    cases = itertools.product((0, 0x2C, 0x2D, 0x2E, 255, 0xFFFF002D),
                              (512, word, word-4, word-8),
                              (0, 0x80000000, 0xFFFFFFFF))
    count = 0
    for event, payload, current in cases:
        for first, second in itertools.product((current, 1), (current, 2)):
            buf = bytearray(range(256))*3
            struct.pack_into('>I', buf, word, current)
            struct.pack_into('>IIBB', buf, payload, first, second, 0, 255)
            cpu.mem_write(data, bytes(buf))
            for register, value in [(reg.UC_MIPS_REG_A0, data), (reg.UC_MIPS_REG_A1, data+payload),
                                    (reg.UC_MIPS_REG_A2, event), (reg.UC_MIPS_REG_SP, stack),
                                    (reg.UC_MIPS_REG_RA, end)]:
                cpu.reg_write(register, value)
            cpu.emu_start(entry, end, count=30)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            selected = struct.unpack_from('>I', buf, word)[0]
            if event & 255 == 0x2D and selected in (first, second):
                # Retail reads the companion byte after storing the new word.
                index = int(selected == first)
                struct.pack_into('>I', buf, word, (first, second)[index])
                buf[identity] = buf[payload+8+index]
            assert cpu.mem_read(data, len(buf)) == buf
            count += 1
    return count


HARNESS = r"""
static int run(void) {
    static union { s32 align; u8 bytes[512]; } record, expected;
    OwnerSwapEvent swap;
    int event, match, i;
    for (event = 0; event < 256; ++event) {
        for (match = 0; match < 4; ++match) {
            s32 current = -3;
            swap.first = match & 1 ? current : 42;
            swap.second = match & 2 ? current : -57;
            swap.firstId = 0;
            swap.secondId = 255;
            for (i = 0; i < 512; ++i) record.bytes[i] = i;
            __builtin_memcpy(record.bytes + WORD, &current, 4);
            expected = record;
            if (event == 45 && match) {
                s32 next = match & 1 ? swap.second : swap.first;
                __builtin_memcpy(expected.bytes + WORD, &next, 4);
                expected.bytes[ID] = match & 1 ? 255 : 0;
            }
            FUNCTION(record.bytes, (u8 *)&swap, event);
            for (i = 0; i < 512; ++i)
                if (record.bytes[i] != expected.bytes[i]) return 1;
        }
    }
    return 0;
}
"""


def native(tmp, source, name, word, identity):
    start = source.index('void ' + name + '(')
    definitions = source[source.rindex('typedef struct', 0, source.index('} OwnerSwapEvent;')):
                         source.index('} OwnerSwapLink;')+len('} OwnerSwapLink;')]
    body = source[start:source.index('\n}', start)+2]
    unit, exe = tmp / 'native.c', tmp / 'native'
    unit.write_text('typedef unsigned char u8; typedef int s32;\n' + definitions + '\n' + body +
                    HARNESS.replace('FUNCTION', name).replace('WORD', str(word)).replace('ID', str(identity))
                    + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start'))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), unit, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    for unit, handlers in UNITS.items():
        source = (GAME / f'src/game/generated_{unit}.c').read_text()
        obj, _ = compile_owner(ROOT, tmp, source, 'raw' + unit)
        text, symbols, refs = parse_object(obj)
        for entry, registry, word, identity, slot in handlers:
            name = f'func_{entry:X}'
            assert name not in guards
            i, size = symbols[name]['value'], symbols[name]['size']
            assert size == 92 and not any(i <= k < i+size for k in refs)
            code = text[i:i+size]
            offset = elf_slot_offset(elf, entry, slot)
            start = entry - 0x15000000 + 0x2D4B0
            assert code + bytes(slot-size) == elf[offset:offset+slot] == rom[start:start+slot]
            pointer = struct.pack('>I', entry)
            assert rom.count(pointer) == 1 and rom[registry:registry+4] == pointer
            assert struct.pack('>I', 0x0C000000 | ((entry >> 2) & 0x3FFFFFF)) not in rom
            n = guest(entry, code, word, identity)
            native(tmp, source, name, word, identity)
            print(name, n, 'guest cases and 3 x 1024 native cases passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
