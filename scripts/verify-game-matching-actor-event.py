"""Verify the type-one event handler and both stores on the clear path."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_HOOK_MEM_WRITE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game_161520.c'
NAME = 'func_151355B8'
ENTRY, FOLLOW = 0x151355B8, 0x1516972C


def images(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    assert len(code) == 160 and len(refs) == 1
    assert (code, refs) == payload(GAME / obj, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}

    def checked(address, size):
        offset = elf_slot_offset(elf, address, size)
        data = elf[offset:offset+size]
        pos = address - (0x14FD2B50 if address < 0x80000000 else 0x7FE5B540)
        assert data == rom[pos:pos+size]
        return data

    assert checked(ENTRY, 160) == struct.pack('>40I', *bound_blob(code, refs, symbols))
    caller = checked(0x15135480, 0xDC)
    dispatcher = 'func_15135480'
    raw, bindings = payload(tmp / 'raw.o', dispatcher)
    assert (raw, bindings) == payload(GAME / obj, dispatcher)
    assert caller == struct.pack('>55I', *bound_blob(raw, bindings, symbols))
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == dispatcher for r in csv.DictReader(stream))
    assert struct.unpack('>55I', caller).count(0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)) == 1
    return checked


def dispatch(checked):
    entry = 0x15135480
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15130000, 0x40000)
    actor, event, sp, end = 0x40000, 0x50000, 0x70000, 0x80000
    cpu.mem_write(entry, checked(entry, 220))
    calls = []

    def visit(machine, pc, size, user):
        calls.append((pc, *(machine.reg_read(reg.UC_MIPS_REG_A0 + i)
                            for i in range(1 if pc == FOLLOW else 3))))

    handlers = {1: ENTRY, 2: 0x1513555C}
    for addr in [*handlers.values(), FOLLOW]:
        cpu.mem_write(addr, struct.pack('>II', 0x03E00008, 0))
        cpu.hook_add(UC_HOOK_CODE, visit, begin=addr, end=addr)

    ids = (0, 1, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 0x12345678)
    count = 0
    for left, right, current, mode, code, flag in itertools.product(
            ids, ids, ids, range(4), (0, 45, 1, 255), range(2)):
        data = struct.pack('>III', left, right, 0x12345678)
        expected = bytearray(128)
        expected[80] = mode
        expected[24] = data[4] ^ flag
        struct.pack_into('>I', expected, 28, current)
        cpu.mem_write(actor, bytes(expected))
        cpu.mem_write(event, data)
        if code == 45 and current in (left, right):
            first = current == left
            expected[24] = data[9 if first else 8]
            struct.pack_into('>I', expected, 28, right if first else left)
        want = []
        if mode in handlers:
            want.append((handlers[mode], actor, event, code))
        elif not code and (current == left or not flag):
            want.append((FOLLOW, actor))
        calls.clear()
        for register, value in [(reg.UC_MIPS_REG_A0, actor), (reg.UC_MIPS_REG_A1, event),
                                (reg.UC_MIPS_REG_A2, code), (reg.UC_MIPS_REG_SP, sp),
                                (reg.UC_MIPS_REG_RA, end)]:
            cpu.reg_write(register, value)
        cpu.emu_start(entry, end, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert calls == want and cpu.mem_read(actor, 128) == expected
        assert cpu.mem_read(event, 12) == data
        count += 1
    print(count, 'dispatcher cases passed')


def guest(checked):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15130000, 0x40000)
    actor, event, sp, end = 0x40000, 0x50000, 0x70000, 0x80000
    cpu.mem_write(ENTRY, checked(ENTRY, 160))
    cpu.mem_write(FOLLOW, struct.pack('>II', 0x03E00008, 0))

    def visit(machine, pc, size, user):
        calls.append(machine.reg_read(reg.UC_MIPS_REG_A0))

    def store(machine, access, address, size, value, user):
        stores.append((address, size, value & 0xFFFFFFFF))

    cpu.hook_add(UC_HOOK_CODE, visit, begin=FOLLOW, end=FOLLOW)
    cpu.hook_add(UC_HOOK_MEM_WRITE, store, begin=actor, end=actor+127)
    count = 0
    for action, mode, flags in itertools.product(
            range(256), range(4), (0, 1, 0x80000000, 0xFFFFFFFF, 0xA5A5A5A5)):
        calls, stores = [], []
        data = bytearray([0xAB]*128)
        struct.pack_into('>I4xB3xI', data, 16, flags, 255, 0x80000001)
        key = struct.pack('>IB3x', 0x80000001 ^ (mode & 1), 255 - (mode >> 1))
        cpu.mem_write(actor, bytes(data))
        cpu.mem_write(event, key)
        for register, value in zip(('A0', 'A1', 'A2', 'RA', 'SP'), (actor, event, action, end, sp)):
            cpu.reg_write(getattr(reg, 'UC_MIPS_REG_' + register), value)
        cpu.emu_start(ENTRY, end, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert calls == ([actor] if mode != 3 and action == 0 else [])
        clear = mode != 3 and action == 3
        assert stores == ([(actor+16, 4, flags & ~1)]*2 if clear else [])
        if clear:
            struct.pack_into('>I', data, 16, flags & ~1)
        assert cpu.mem_read(actor, 128) == data and cpu.mem_read(event, 8) == key
        count += 1
    print(count, 'guest cases passed')


DRIVER = r"""
#include <ultra64.h>
typedef struct { s32 words[32]; } struct102;
static struct102 actor;
static int calls;
static void func_1516972C(struct102 *p) {
    calls += p == &actor ? 1 : 2;
}
@body
static int run(void) {
    int action, mode;
    for (action = 0; action < 256; action++) for (mode = 0; mode < 4; mode++) {
        s32 event[2] = {-7, 0};
        ((u8*)event)[4] = 255;
        actor.words[4] = -1;
        actor.words[7] = -7 + (mode & 1);
        ((u8*)&actor)[24] = 255 - (mode >> 1);
        calls = 0;
        func_151355B8(&actor, event, action);
        if (actor.words[4] != (action == 3 && mode != 3 ? -2 : -1)) return 1;
        if (calls != (action == 0 && mode != 3)) return 2;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / UNIT).read_text()
    start = text.index('void ' + NAME + '(struct102 *actor')
    body = text[start:text.index('\n}', start)+2]
    variants = [body, body.replace('~1', '~2'), body.replace(' || ', ' && ', 1)]
    src, exe = tmp / 'test.c', tmp / 'test'
    for status, variant in enumerate(variants):
        src.write_text(DRIVER.replace('@body', variant) + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt) + ['-mstackrealign', str(src), '-o', str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == status
    print('1024 SDK32 cases and two negative controls passed per profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        checked = images(Path(directory))
        dispatch(checked)
        guest(checked)
        native(Path(directory))
