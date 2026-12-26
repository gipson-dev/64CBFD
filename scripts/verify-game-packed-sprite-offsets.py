"""Check packed sprite motion, both dispatch windows and the retail follow-up."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

UNIT = 'src/game/generated_1B9F30.c'
NAME = 'func_1518CCA8'
ENTRY, FOLLOW = 0x1518CCA8, 0x151927C0
WINDOWS = [(0x15167E80, 0x15167EC0, 0x2F), (0x151689D4, 0x15168A04, 0xB2)]


def images(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    assert len(code) == 108 and len(refs) == 2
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

    assert checked(ENTRY, 120) == struct.pack('>27I', *bound_blob(code, refs, symbols)) + bytes(12)
    assert checked(0x8008C9C8 + 9*4, 4) == struct.pack('>I', ENTRY)
    assert checked(0x8008D5D0 + 4, 4) == struct.pack('>I', FOLLOW)
    return checked


def guest(checked):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15160000, 0x40000)
    record, sp = 0x40000, 0x70000
    for address, size in [(ENTRY, 108), (FOLLOW, 60), (0x8008C9EC, 4), (0x8008D5D4, 4)]:
        cpu.mem_write(address & 0x1FFFFFFF, checked(address, size))

    def visit(machine, pc, size, user):
        assert machine.reg_read(reg.UC_MIPS_REG_A0) == record
        calls.append(pc)

    for target in (ENTRY, FOLLOW):
        cpu.hook_add(UC_HOOK_CODE, visit, begin=target, end=target)
    count = 0
    for start, end, index in WINDOWS:
        cpu.mem_write(start, checked(start, end-start))
        cpu.hook_add(UC_HOOK_CODE, lambda m, pc, size, data: m.emu_stop(), begin=end, end=end)
        for packed, x, y, z, tag in itertools.product(
                (0, 1, 0xFFFF, 0x7FFFFFFF, 0x80000000, 0xFFFF0001, 0xFFFFFFFF),
                (0, 32767, 32768, 65535), (0, 32767, 32768, 65535),
                (0, 1, 65535), (0, 1, 0xF0, 0xF1)):
            calls = []
            data = bytearray([0xA5]*184)
            data[index] = 9
            struct.pack_into('>I', data, 20, packed)
            struct.pack_into('>HHHBB', data, 52, x, y, z, 7, tag)
            cpu.mem_write(record, bytes(data))
            cpu.reg_write(reg.UC_MIPS_REG_A0, record)
            cpu.reg_write(reg.UC_MIPS_REG_A3, 1)
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.emu_start(start, end+4, count=100)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert cpu.reg_read(reg.UC_MIPS_REG_A0) == record
            struct.pack_into('>HH', data, 52, (x+(packed >> 16)) & 65535, (y+packed) & 65535)
            dispatch = z == 0 and tag & 15
            if dispatch:
                half = (packed & 255) >> 1
                struct.pack_into('>HH', data, 20, half, half)
                struct.pack_into('>HBB', data, 56, 300, 10, 0)
            assert calls == ([ENTRY, FOLLOW] if dispatch else [ENTRY])
            assert cpu.mem_read(record, len(data)) == data
            count += 1
    print(count, 'connected dispatch cases passed')


DRIVER = r"""
#include <ultra64.h>
@type
static Generated1B9F30Record sprite;
static int calls;
static void follow(Generated1B9F30Record *p) {
    calls += p == &sprite ? 1 : 2;
}
void (*D_8008D5D0[])(Generated1B9F30Record *) = {0, follow};
@body
static int run(void) {
    u32 i, mode;
    for (i = 0; i < 65536; i++) for (mode = 0; mode < 4; mode++) {
        u32 packed = ((65535 - i) << 16) | i;
        sprite.packedOffset = packed;
        sprite.x = 32767;
        sprite.y = -32768;
        sprite.z = mode >> 1;
        sprite.callback = 0xF0 | (mode & 1);
        calls = 0;
        func_1518CCA8(&sprite);
        if (sprite.x != (s16)(32767 + (packed >> 16)) ||
            sprite.y != (s16)((s32)i - 32768)) return 1;
        if (calls != (mode == 1)) return 2;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / UNIT).read_text()
    layout = text[text.index('typedef struct {'):text.index('extern void (*D_8008D5D0')]
    start = text.index('void ' + NAME + '(')
    body = text[start:text.index('\n}', start)+2]
    variants = [body, body.replace('>> 16', '>> 15'), body.replace('z == 0', 'z != 0')]
    src, exe = tmp / 'test.c', tmp / 'test'
    for status, variant in enumerate(variants):
        src.write_text(DRIVER.replace('@type', layout).replace('@body', variant) + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt) + ['-mstackrealign', str(src), '-o', str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == status
    print('262144 SDK32 cases and two negative controls passed per profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        guest(images(Path(directory)))
        native(Path(directory))
