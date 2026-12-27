"""Verify health pickup scheduling, bindings, contact, removal and respawn."""
import csv
from pathlib import Path
import random
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_F0, UC_MIPS_REG_F12,
                                UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_SP)
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

OWNER = 'src/game/generated_142560.c'
FUNCTION = 'func_15119FC0'
ENTRY = 0x15119FC0


def replay(rom, code):
    pc = ENTRY

    def f(x):
        return struct.unpack('>I', struct.pack('>f', x))[0]

    def put(a, v, n=4):
        u.mem_write(a & 0xffffff, (v & (1 << 8 * n) - 1).to_bytes(n, 'big'))

    def get(a, n=4):
        return int.from_bytes(u.mem_read(a & 0xffffff, n), 'big')

    def reg(j):
        return u.reg_read(UC_MIPS_REG_A0 + j)
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    u.mem_map(0, 0x400000)
    u.mem_map(0x15000000, 0x200000)
    u.mem_map(0x10000000, 0x20000)
    u.mem_write(0x15000000, rom[0x2d4b0:0x22d4b0])
    u.mem_write(0x82b20, rom[0x2275e0:0x2575e0])
    assert get(0x88d50) == pc
    u.mem_write(pc, code)
    actor = 0x800cc2d0
    rec = 0x80100000

    def hook(u, a, size, data):
        if a in (pc + 18 * 4, pc + 28 * 4, pc + 52 * 4):
            trig.append(u.reg_read(UC_MIPS_REG_F0))
            return
        if a in (0x15047c00, 0x15047d60):
            calls.append((a, u.reg_read(UC_MIPS_REG_F12)))
            return
        if a == 0x1507c3e0:
            j = (reg(0) - actor) // 812
            calls.append((a, j))
            for i, v in enumerate([actors[j][6], 20, 30]):
                put(reg(i + 1), v, 2)
        elif a == 0x15060ba4:
            assert reg(1) == 1
            calls.append((a, (reg(0) - actor) // 812))
            return
        elif a == 0x1508ee0c:
            assert reg(0) == 2 and reg(1) == index
            calls.append((a, index))
        elif a == 0x10010344:
            assert reg(0) == 463 and reg(2) == 0x7d00 and (reg(3) == 200) and (get(u.reg_read(UC_MIPS_REG_SP) + 16) == 2500)
            calls.append((a, (reg(1) - actor) // 812))
        elif a == 0x151d69b4:
            assert reg(0) == rec
            calls.append((a, (reg(1) - actor) // 812))
        u.reg_write(UC_MIPS_REG_PC, u.reg_read(UC_MIPS_REG_RA))
    for a in (0x15047c00, 0x15047d60, 0x1507c3e0, 0x15060ba4, 0x1508ee0c, 0x10010344, 0x151d69b4, pc + 18 * 4, pc + 28 * 4, pc + 52 * 4):
        u.hook_add(UC_HOOK_CODE, hook, begin=a, end=a)
    rng = random.Random(733)
    for k in range(2048):
        calls = []
        trig = []
        actors = []
        index = k % 9
        count = k // 9 % 5
        dt = 1 + k % 4
        speed = f(dt * 0.5)
        timer = [0, 0, 0, 0, 0, 0, 0, 1, 2, 31, 32, 33, 60][k % 13]
        config = [0, 0, 1, 0x10000, 0x20008, 0x80000000][k // 5 % 6]
        phase = f(rng.choice([0.0, 18.84, rng.uniform(0, 18.8)]))
        u.mem_write(rec & 0xffffff, bytes(160))
        u.mem_write(actor & 0xffffff, bytes(812 * 4))
        put(0x8fd8c, count, 1)
        put(0xdbef4, rec - index * 160)
        put(0xbe9a4, speed)
        put(0xbe9e4, dt)
        base = 0 if k % 2 else 120
        for off, v in [(60, config), (124, phase), (128, base), (132, timer)]:
            put(rec + off, v)
        for off, v in [(16, 100), (18, 110), (20, 200)]:
            put(rec + off, v, 2)
        for j in range(4):
            p = actor + 812 * j
            active = rng.choice([0, 4, 4, 4, 4])
            flag = rng.choice([255, 0, 0, 0, 0])
            health = rng.choice([0, 1, 3, 5, 6, 6])
            x = f(rng.choice([100, 105, 120, 180, 200]))
            y = f(rng.choice([-150, 0, 110, 130, 400]))
            z = f(rng.choice([200, 202, 225]))
            height = rng.choice([40, 120, 180])
            actors.append([active, flag, health, x, y, z, height])
            for off, v in [(0, active), (20, x), (24, y), (28, z)]:
                put(p + off, v)
            put(p + 295, flag, 1)
            put(p + 458, health, 1)
        u.reg_write(UC_MIPS_REG_A0, rec)
        u.reg_write(UC_MIPS_REG_RA, 0x15000040)
        u.reg_write(UC_MIPS_REG_SP, 0x80300000)
        u.emu_start(pc, 0x15000040, count=3000)
        assert u.reg_read(UC_MIPS_REG_PC) == 0x15000040 and u.reg_read(UC_MIPS_REG_SP) == 0x80300000
        assert len(trig) == (3 if timer < 32 else 0)
        inp = [index, count, dt, speed, timer, config, phase, base] + (trig or [0] * 3) + sum(actors, []) + [get(0xa3170 + i * 4) for i in range(4)]
        out = [get(rec + i) for i in (0, 4, 8, 124, 128, 132)] + [get(rec + 18, 2)] + [get(rec + i, 1) for i in (79, 110, 112, 138)] + [get(actor + j * 812 + 458, 1) for j in range(4)]
        yield (struct.pack('<43I', *inp), struct.pack('<15I', *out), calls, bytes(u.mem_read(0x100000, 160)), bytes(u.mem_read(0xcc2d0, 812 * 4)))


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        guards = [(int(r['offset'], 0), int(r['expected'], 0), int(r['replacement'], 0),
                   r['expected_relocations'], r['replacement_relocations'])
                  for r in csv.DictReader(stream) if r['function'] == FUNCTION]
    binding = 'R_MIPS_HI16:D_8008FD8C'
    assert guards == [(228, 0x3C030000, 0x24120031, binding, '-'),
                      (232, 0x24120031, 0x3C030000, '-', binding)]
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    assert chr(32) not in str(raw)
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, FUNCTION)
    target, bindings = payload(GAME / obj, FUNCTION)
    assert len(code) == len(target) == 1104 and len(refs) == len(bindings) == 32
    assert code[:228] + code[232:236] + code[228:232] + code[236:] == target
    assert refs[228] == [('R_MIPS_HI16', 'D_8008FD8C')] and 232 not in refs
    assert {232 if i == 228 else i: row for i, row in refs.items()} == bindings
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    pos = elf_slot_offset(elf, ENTRY, 1104)
    offset = ENTRY - 0x15000000 + 0x2D4B0
    retail = rom[offset:offset+1104]
    assert struct.pack('>276I', *bound_blob(target, bindings, symbols)) == retail == elf[pos:pos+1104]
    raw = struct.pack('>276I', *bound_blob(code, refs, symbols))
    expected = list(replay(rom, retail))
    assert len(expected) == 2048 and list(replay(rom, raw)) == expected
    for i, name in enumerate(['in', 'out']):
        (tmp / ('native.' + name)).write_bytes(b''.join(x[i] for x in expected))
    print('274 direct words, 2 guards, 32 bindings, 2048 paired guest cases')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
