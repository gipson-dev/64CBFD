"""Verify the compact timed callback against the US image and native tests."""
import csv
import itertools
from pathlib import Path
import struct
import sys
import tempfile
import unittest

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_timed_callback_record import GameCompactTimedCallbackRecordTests
from tools.experiments.game_owner_radial_height_match import elf_slot_offset

GAME = ROOT / 'conker'
ENTRY, DATA, STACK = 0x1515FFEC, 0x300000, 0x31F000
CALLBACK, RELEASE, END = 0x15161000, 0x1516972C, 0x15162000


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(DATA, 0x20000)
    cpu.mem_map(0x80000, 0x40000)
    cpu.mem_map(0x15150000, 0x20000)
    cpu.mem_write(ENTRY, code)
    # Stop at each helper to inspect its argument and simulate a caller-saved clobber.
    cases = itertools.product((0, 1, 254, 255), (-1, 0, 1), (-32768, -1, 0, 1, 32767),
                              (-1, 0, 1, 32768), (0, 1, -1))
    for count, (flags, index, timer, delta, answer) in enumerate(cases, 1):
        record = bytearray(range(64))
        record[14:16] = bytes((flags, index & 255))
        struct.pack_into('>h', record, 18, timer)
        cpu.mem_write(DATA, bytes(record))
        cpu.mem_write(0xBE9E4, struct.pack('>i', delta))
        cpu.mem_write(0x8B0D0, struct.pack('>II', CALLBACK, CALLBACK+4))
        cpu.reg_write(reg.UC_MIPS_REG_A0, DATA)
        cpu.reg_write(reg.UC_MIPS_REG_RA, END)
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        if flags & 1:
            timer = ((timer - delta + 32768) & 65535) - 32768
            struct.pack_into('>h', record, 18, timer)
        expired = flags & 1 and timer < 0
        calls = [] if expired or index == -1 else [CALLBACK + 4*index]
        if expired or (calls and answer == 0):
            calls.append(RELEASE)
        pc = ENTRY
        for stop in calls + [END]:
            cpu.emu_start(pc, stop, count=60)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            assert cpu.mem_read(DATA, 64) == record
            if stop != END:
                assert cpu.reg_read(reg.UC_MIPS_REG_A0) == DATA
                pc = cpu.reg_read(reg.UC_MIPS_REG_RA)
                cpu.reg_write(reg.UC_MIPS_REG_V0, answer & 0xFFFFFFFF)
                cpu.reg_write(reg.UC_MIPS_REG_V1, 255)
                cpu.reg_write(reg.UC_MIPS_REG_A0, 0)
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
    print(count, 'guest cases passed')


def verify(tmp):
    name = 'func_1515FFEC'
    source = (GAME / 'src/game/generated_18D250.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == name for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    i, size = symbols[name]['value'], symbols[name]['size']
    assert size == 164
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    assert len(relocs) == 5
    code = struct.pack('>41I', *bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, ENTRY, size)
    assert code == elf[offset:offset+size] == rom[0x18D49C:0x18D540]
    assert struct.unpack_from('>I', rom, 0x2309F8)[0] == ENTRY
    guest(code)
    tests = unittest.defaultTestLoader.loadTestsFromTestCase(GameCompactTimedCallbackRecordTests)
    result = unittest.TextTestRunner().run(tests)
    assert result.wasSuccessful() and not result.skipped and result.testsRun >= 8


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
