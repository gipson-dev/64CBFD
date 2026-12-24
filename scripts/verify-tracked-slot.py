"""Check the tracked slot callback and both registry entries against the US ROM."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
CALLER = 0x1516944C
HANDLER = 0x151AE640
TYPES = (0x2F, 0x4E)


def guest(cpu):
    data, end, stack = 0x300000, 0x301000, 0x301800
    cpu.mem_map(data, 0x2000)
    cpu.mem_map(0xDC000, 0x2000)
    calls = []

    def record_call(machine, address, size, context):
        calls.append(tuple(machine.reg_read(r) for r in (
            reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2)))

    cpu.hook_add(UC_HOOK_CODE, record_call, begin=HANDLER, end=HANDLER)
    cases = itertools.product(TYPES, (0, 1), range(256), range(4))
    count = 0
    for kind, bank, command, match in cases:
        cpu.mem_write(0xDCE50, bytes(0x340))
        cpu.mem_write(0xDCE50 + bank*0x1A0 + kind*4, struct.pack('>I', data))
        buf = bytearray(range(256))*2
        struct.pack_into('>I', buf, 8, 0)
        # Keep the generic 0x0F/0x10 release check on its mismatch path.
        buf[12] = 0x55
        current = 0x80000001
        first = current if match & 1 else 0x12345678
        second = current if match & 2 else 0xFFFFFFFF
        struct.pack_into('>I', buf, 0x44, current)
        struct.pack_into('>II', buf, 256, first, second)
        cpu.mem_write(data, bytes(buf))
        for register, value in [(reg.UC_MIPS_REG_A0, kind), (reg.UC_MIPS_REG_A1, data+256),
                                (reg.UC_MIPS_REG_A2, command | 0xAB000000),
                                (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, end)]:
            cpu.reg_write(register, value)
        if command == 0 and match & 1:
            struct.pack_into('>I', buf, 0x44, 0)
        elif command == 45 and match:
            struct.pack_into('>I', buf, 0x44, second if match & 1 else first)
        calls.clear()
        cpu.emu_start(CALLER, end, count=288)
        assert calls == [(data, data+256, command)], (kind, bank, command, match, calls)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.mem_read(data, len(buf)) == buf, (kind, bank, command, match)
        assert cpu.mem_read(0xDD190, 1) == b'\0'
        count += 1
    print(count, 'MIPS dispatcher cases passed')


def native(tmp, source):
    unit, exe = tmp / 'slot.c', tmp / 'slot'
    start = source.rindex('void func_151AE640(')
    code = 'typedef unsigned char u8; typedef int s32;\n' + source[start:source.index('\n}', start)+2]
    code += """
static int run(void) {
    static s32 owner[32];
    int cmd, match, i;
    for (cmd = 0; cmd < 256; ++cmd)
    for (match = 0; match < 4; ++match) {
        s32 event[2] = {match & 1 ? -2 : 1, match & 2 ? -2 : -1};
        s32 expected = -2;
        owner[17] = -2;
        if (!cmd && (match & 1)) expected = 0;
        if (cmd == 45 && match) expected = event[match & 1];
        func_151AE640((u8 *)owner, event, cmd);
        for (i = 0; i < 32; ++i)
            if (owner[i] != (i == 17 ? expected : 0)) return 1;
    }
    return 0;
}
"""
    unit.write_text(code + START.replace(
        'void _start', '__attribute__((force_align_arg_pointer)) void _start'))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), unit, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '1024 native cases passed')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    source = (GAME / 'src/game/generated_1D92F0.c').read_text()
    name = 'func_151AE640'
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert name not in {row['function'] for row in csv.DictReader(stream)}
    obj, _ = compile_owner(ROOT, tmp, source, name)
    text, symbols, refs = parse_object(obj)
    i = symbols[name]['value']
    assert symbols[name]['size'] == 112 and not any(i <= k < i+112 for k in refs)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x80000, 0x10000)
    for entry, size in [(CALLER, 0x1A4), (0x1516968C, 0x50), (HANDLER, 112)]:
        at = elf_slot_offset(elf, entry, size)
        start = entry - 0x15000000 + 0x2D4B0
        code = rom[start:start+size]
        assert code == elf[at:at+size]
        if entry == HANDLER:
            assert code == text[i:i+112]
        cpu.mem_write(entry, code)
    for kind, offset in zip(TYPES, (0x230910, 0x230F5C)):
        addr = 0x8008B4A8 + kind*0x34 + 0x1C
        at = elf_slot_offset(elf, addr, 4)
        assert rom[offset:offset+4] == elf[at:at+4] == struct.pack('>I', HANDLER)
        cpu.mem_write(addr & 0x7FFFFFFF, rom[offset:offset+4])
    assert rom.count(struct.pack('>I', HANDLER)) == 2
    for opcode in (0x08000000, 0x0C000000):
        assert struct.pack('>I', opcode | ((HANDLER >> 2) & 0x3FFFFFF)) not in rom
    guest(cpu)
    native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
