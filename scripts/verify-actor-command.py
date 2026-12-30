"""Verify the type-2 actor dispatcher and its case-local 16.16 speed conversion."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_command_15097a8c_schedule import rows
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_15097A8C'
ENTRY = 0x15097A8C
TABLE = 0x8009DF50
TARGET = 'build/src/game/generated_C4DC0.c.o'


def speed_cases(code, table):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    args, actor, stack = 0x20000, 0x30000, 0x40000
    cpu.mem_map(args, 0x30000)
    cpu.mem_map(0x9D000, 0x2000)
    cpu.mem_map(0x15000000, 0x100000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(TABLE & 0x1FFFFFFF, table)
    calls = []

    def helper(machine, pc, size, data):
        if pc == 0x1505EEF4:
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == 1
            machine.reg_write(reg.UC_MIPS_REG_V0, actor)
        else:
            calls.append(tuple(machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(3)))

    for pc in (0x1505EEF4, 0x15062BDC):
        cpu.mem_write(pc, bytes.fromhex('03E0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)

    values = (-(1 << 31), -16777217, -98304, -65536, -1, 0, 1, 32768, 65536,
              131073, 16777217, (1 << 31)-1)
    for value in values:
        calls.clear()
        cpu.mem_write(args, struct.pack('>3i', 1, 0x3A, value))
        for register, initial in ((reg.UC_MIPS_REG_A0, 1), (reg.UC_MIPS_REG_A1, 0x3A),
                                  (reg.UC_MIPS_REG_A2, args), (reg.UC_MIPS_REG_SP, stack),
                                  (reg.UC_MIPS_REG_RA, 0x15001000)):
            cpu.reg_write(register, initial)
        cpu.emu_start(ENTRY, 0x15001000, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x15001000
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        bits, = struct.unpack('>I', struct.pack('>f', value / 65536))
        assert calls == [(actor, bits, bits)], (value, calls, bits)
    return len(values)


def verify(raw, obj, ledger, linked):
    elf = linked.read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    with ledger.open() as stream:
        actual = [r for r in csv.reader(stream) if r[1] == NAME]
    assert actual == list(csv.reader(rows(raw, linked))) and len(actual) == 234
    assert all(row[8:] == ['', '', 'false'] for row in actual)
    pos = elf_slot_offset(elf, ENTRY, 8584)
    code = elf[pos:pos+8584]
    assert code == rom[0xC4F3C:0xC4F3C+8584]
    pos = elf_slot_offset(elf, 0x800884D8, 4)
    assert elf[pos:pos+4] == rom[0x22CF98:0x22CF9C] == struct.pack('>I', ENTRY)
    pos = elf_slot_offset(elf, TABLE, 568)
    table = elf[pos:pos+568]
    for path in (raw, obj):
        body, refs = payload(path, NAME)
        assert len(body) == 8584 and len(refs) == 217
        addresses = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
        addresses['.rodata'] = TABLE
        bound = struct.pack('>2146I', *bound_blob(body, refs, addresses, elf_order=True))
        if path == obj:
            assert bound == code
        print(path.name, speed_cases(bound, table), 'speed cases passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line]
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        raw = Path(folder) / 'actor.o'
        subprocess.run(cmd[:-2]+[raw, cmd[-1]], cwd=GAME, check=True)
        verify(raw, GAME / TARGET, GAME / 'retail_word_patches.us.csv', GAME / 'build/conker.us.elf')
