"""Check vertex UV wave scheduling, bindings and observable MIPS behavior."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

OWNER = 'src/game/generated_142560.c'
FUNCTION = 'func_1511D394'
ENTRY = 0x1511D394


def guest(blob, symbols):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000000, 0x10000)
    cpu.mem_write(ENTRY, blob)
    record = 0x200000
    stop = 0x15001000
    calls = []

    def helper(uc, address, size, name):
        arg = uc.reg_read(reg.UC_MIPS_REG_A0)
        calls.append((name, arg))
        if name == 'func_151149AC':
            value = record + 256 if mode else 0
        elif name == 'allocate_memory':
            assert [uc.reg_read(r) for r in (reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2,
                                             reg.UC_MIPS_REG_A3)] == [1, 0, 0]
            value = record + 0x700
        else:
            value, = struct.unpack('>I', struct.pack('>f', (arg - 128) / 128))
        uc.reg_write(reg.UC_MIPS_REG_V0, value)

    for name in ('func_151149AC', 'allocate_memory', 'func_150489B0', 'func_15048A40'):
        address = symbols[name]
        # jr ra, with mtc1 v0,f0 for the controlled float returns
        cpu.mem_write(address, struct.pack('>II', 0x03E00008, 0x44820000 if '15048' in name else 0))
        cpu.hook_add(UC_HOOK_CODE, helper, name, address, address)
    results = []
    for i in range(512):
        mode, active, preset = i % 4, i >> 2 & 1, i >> 3 & 1
        n = (0, 1, 4, 9)[i >> 4 & 3]
        data = bytearray(2048)
        struct.pack_into('>H', data, 0x16, n)
        struct.pack_into('>III', data, 0x20, record+0x400, record+0x500, record+0x600)
        struct.pack_into('>I', data, 0x3C, 0xABCD0000 | preset << 8 | (i & 255))
        struct.pack_into('>Iff', data, 0x7C, record+0x700 if mode == 3 else 0,
                         -0.125, 1.0 if i & 128 else -0.25)
        struct.pack_into('>I', data, 0x17C, record+512 if mode >= 2 else 0)
        struct.pack_into('>H', data, 516, (i * 991) & 65535)
        for j in range(9):
            for buf in range(3):
                struct.pack_into('>hh', data, 0x408 + buf*256 + j*16, -300+j,
                                 (2049 if i & 64 else 2048) - j)
            struct.pack_into('>h', data, 0x700+j*2, 37+j)
        cpu.mem_write(record, bytes(data))
        cpu.mem_write(0x89444, b''.join(struct.pack('>ffHHBxHBBxx', 0.5, 0.25, 30, 120,
                                                   250+p, 300, 19, 254-p) for p in range(2)))
        cpu.mem_write(0xBE9C0, bytes([active]))
        cpu.mem_write(0xBE9E4, struct.pack('>I', 3))
        calls.clear()
        cpu.reg_write(reg.UC_MIPS_REG_A0, record)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x300000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(ENTRY, stop, count=2000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x300000
        assert calls[0] == ('func_151149AC', i & 255)
        assert len(calls) == (1, 1, 5, 4)[mode]
        if mode == 2:
            assert calls[1] == ('allocate_memory', 2*n)
        results.append((tuple(calls), cpu.mem_read(record, 2048), cpu.mem_read(0x89444, 40)))
    return results


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        guards = [(int(r['offset'], 0), int(r['expected'], 0), int(r['replacement'], 0))
                  for r in csv.DictReader(stream) if r['function'] == FUNCTION]
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    target, bindings = payload(GAME / obj, FUNCTION)
    assert len(code) == len(target) == 1064 and refs == bindings and len(refs) == 11
    assert [g[0]//4 for g in guards] == [4, 6, 76, 77, 80, 90]
    assert guards == [(i*4, a, b) for i, (a, b) in enumerate(zip(
        struct.unpack('>266I', code), struct.unpack('>266I', target))) if a != b]
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    pos = elf_slot_offset(elf, ENTRY, 1064)
    offset = ENTRY - 0x15000000 + 0x2D4B0
    retail = rom[offset:offset+1064]
    assert struct.pack('>266I', *bound_blob(target, refs, symbols)) == retail == elf[pos:pos+1064]
    raw = struct.pack('>266I', *bound_blob(code, refs, symbols))
    expected = guest(retail, symbols)
    assert guest(raw, symbols) == expected
    bad = bytearray(raw)
    bad[6*4+3] = 0x7F
    try:
        guest(bytes(bad), symbols)
    except AssertionError:
        pass
    else:
        raise AssertionError('lookup mask mutation escaped')
    print('260 direct words, 6 guards, 11 bindings, 512 guest cases, mask control passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
