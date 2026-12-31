"""Compare both ends of the Init heap against the US allocator."""
import csv
import itertools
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

NAME = 'func_10003C6C'
ENTRY, STOP = 0x10003C6C, 0x10010000
HEAP, SP = 0x800E9D10, 0x80080000
TARGET = 'build/src/init_3C40.c.o'


def replay(code, symbols, rom):
    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x200000)
    vm.mem_map(0x10000000, 0x1000000)
    vm.mem_map(0x15000000, 0x100000)
    vm.mem_write(ENTRY, code)
    vm.mem_write(0x2AC34, rom[0x2AC34:0x2AC4C])
    calls = []

    def helper(cpu, pc, size, _):
        if pc == symbols['osSetIntMask']:
            calls.append((pc, cpu.reg_read(reg.UC_MIPS_REG_A0)))
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0x1234)
        else:
            calls.append((pc, None))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for name in ('osSetIntMask', 'func_1000440C', 'func_150AD770'):
        pc = symbols[name]
        vm.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)

    def put(addr, *values):
        vm.mem_write(addr & 0x1FFFFFFF, struct.pack('>' + 'I'*len(values), *values))

    for direction, align, size, mode, layout in itertools.product(
            range(2), range(5), (0, 1, 8, 9, 15, 16, 17, 44, 48, 52, 64, 8191, 16384, 32768),
            (0, 1, 2, 3), range(4)):
        calls.clear()
        vm.mem_write((SP & 0x1FFFFFFF) - 256, bytes([0xA5])*288)
        vm.mem_write(HEAP & 0x1FFFFFFF, bytes([0xA5])*0x5000)
        first = HEAP if layout else 0
        last = first
        if layout == 1:
            put(first, 0, 0, 64, 0, 0)
        elif layout == 2:
            put(first, 0, 0, 0x4000, 0, 0)
        elif layout == 3:
            middle, last = first + 76, first + 128
            put(first, middle, 0, 64, last, 0)
            put(middle, last, first, 0x01000028)
            put(last, 0, middle, 0x4000, 0, first)
        put(0x380B0, last, first, first, last, 0, 0, 0, 0, 0)
        put(0x3C8E0, 0)
        put(0x2AC30, 0x77FF if mode == 3 else 0x7800)
        put(SP+16, 1 if mode == 3 else mode)
        for i, value in enumerate((size, 0x42, align, direction)):
            vm.reg_write(reg.UC_MIPS_REG_A0+i, value)
        vm.reg_write(reg.UC_MIPS_REG_SP, SP)
        vm.reg_write(reg.UC_MIPS_REG_RA, STOP)
        vm.emu_start(ENTRY, STOP, count=2000)
        assert vm.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert vm.reg_read(reg.UC_MIPS_REG_SP) == SP
        result = vm.reg_read(reg.UC_MIPS_REG_V0)
        masks = [arg for pc, arg in calls if pc == symbols['osSetIntMask']]
        assert masks == ([] if mode == 3 else [1, 0x1234])
        assert any(pc == symbols['func_150AD770'] for pc, _ in calls) == (not result and mode == 0)
        if result:
            assert first and HEAP <= result < HEAP + 0x5000
            assert result % (4, 8, 16, 64, 8192)[align] == 0
        if mode == 3 or not first:
            assert not result
        yield ((direction, align, size, mode, layout), result, tuple(calls),
               vm.mem_read(0x380B0, 36), vm.mem_read(0x3C8E0, 4),
               vm.mem_read(HEAP & 0x1FFFFFFF, 0x5000))


def verify(obj, ledger):
    raw, refs = payload(obj, NAME)
    fitted, sites = payload(GAME / TARGET, NAME)
    assert len(raw) == len(fitted) == 1028 and len(refs) == 45 and len(sites) == 41
    with ledger.open() as f:
        rows = [r for r in csv.DictReader(f) if r['function'] == NAME]
    changes = [i for i in range(0, len(raw), 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != sites.get(i)]
    assert len(rows) == 228 and changes == [int(r['offset'], 0) for r in rows]
    for i, row in zip(changes, rows):
        assert row['omit'] == 'false' and not row['insert_after'] and not row['insert_after_relocations']
        for key, data, table in [('expected', raw, refs), ('replacement', fitted, sites)]:
            assert int(row[key], 0) == struct.unpack_from('>I', data, i)[0]
            assert row[key+'_relocations'] == ('|'.join(':'.join(x) for x in table.get(i, [])) or '-')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    pos = elf_slot_offset(elf, ENTRY, 1032)
    truth = rom[0x3C6C:0x4074]
    assert truth == elf[pos:pos+1032] == struct.pack('>257I', *bound_blob(fitted, sites, symbols)) + bytes(4)
    direct = struct.pack('>257I', *bound_blob(raw, refs, symbols))
    count = 0
    for a, b in zip(replay(truth, symbols, rom), replay(direct, symbols, rom), strict=True):
        assert a == b, (a[:3], b[:3], [i for i in range(3, 6) if a[i] != b[i]])
        count += 1
    assert count == 2240
    print(count, 'paired allocator cases passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and f' -o {TARGET}.compact ' in line]
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        obj = Path(folder) / 'allocator.o'
        subprocess.run(cmd[:-2] + [obj, cmd[-1]], cwd=GAME, check=True)
        verify(obj, GAME / 'retail_word_patches.us.csv')
