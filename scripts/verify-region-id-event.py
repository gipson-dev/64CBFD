"""Verify the region ID handler directly and through Game dispatch slot 44."""
import csv
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = 'func_151A5F70'
ENTRY, DISPATCH, CALL = 0x151A5F70, 0x15149434, 0x151A6068
STOP = 0x15000000


def verify_owner(tmp, game):
    obj = 'build/src/game/generated_1D2B10.c.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f' -o {obj}.compact ' in line]
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'owner.o', NAME)
    assert len(raw) == 248 and refs == {200: [('R_MIPS_26', 'func_151A6068')]}
    assert (raw, refs) == payload(GAME / obj, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(row['function'] != NAME for row in csv.DictReader(stream))
    linked = struct.pack('>62I', *bound_blob(raw, refs, {'func_151A6068': CALL}))
    assert linked == game[ENTRY-STOP:CALL-STOP]


def guest(game, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(STOP, 0x200000)
    cpu.mem_write(STOP, game)
    cpu.mem_write(0x82b20, data)
    assert cpu.mem_read(0x8a8d8 + 44*4, 4) == struct.pack('>I', ENTRY)
    record, event, ids, source, other, stack = range(0x100000, 0x106000, 0x1000)

    def put(addr, value):
        cpu.mem_write(addr, struct.pack('>I', value))

    def get(addr):
        return struct.unpack('>I', cpu.mem_read(addr, 4))[0]

    for start in (ENTRY, DISPATCH):
        for i in range(4096):
            flags, disabled, length = (i * 73) & 255, (i >> 2) & 3, ((i >> 4) & 7) - 2
            command = 0x35 if i & 128 else 0x34
            match = (i >> 8) & 7
            replace = bool(i & 2048)
            selected = command == 0x35 and match < length and disabled == 1
            cpu.mem_write(record, bytes(64))
            cpu.mem_write(record+1, b'\x93')
            cpu.mem_write(record+12, b'\xda')
            cpu.mem_write(record+19, bytes([44]))
            put(record+40, source)
            cpu.mem_write(record+44, bytes([match]))
            put(record+48, 0xfedcba98)
            cpu.mem_write(record+52, bytes([flags]))
            cpu.mem_write(source+20, bytes([disabled]))
            cpu.mem_write(other+20, b'\x7e')
            cpu.mem_write(ids, bytes(range(5)))
            cpu.mem_write(event, struct.pack('>iII', length, ids, 0x12345678))
            cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
            cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
            cpu.reg_write(reg.UC_MIPS_REG_S0, 0xba5e)
            for n, arg in enumerate((record, event, command)):
                cpu.reg_write(reg.UC_MIPS_REG_A0 + n, arg)
            # Stop before the effect helper. Simulate its permitted mutations.
            cpu.emu_start(start, CALL if selected else STOP, count=250)
            if selected:
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == CALL
                sp = cpu.reg_read(reg.UC_MIPS_REG_SP)
                assert sp == stack - 64 - (24 if start == DISPATCH else 0)
                args = [cpu.reg_read(reg.UC_MIPS_REG_A0+n) for n in range(4)]
                assert args == [source, 0xfedcba98, flags & 1, flags & 2]
                assert (get(sp+16), get(sp+20)) == (0xda, 0x93)
                if replace:
                    put(record+40, other)
                    put(event+8, 0xdeadbeef)
                cpu.reg_write(reg.UC_MIPS_REG_V0, 0)
                cpu.emu_start(cpu.reg_read(reg.UC_MIPS_REG_RA), STOP, count=40)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 0xba5e
            assert get(record+56) == (get(event+8) if selected else 0)
            assert cpu.mem_read(source+20, 1)[0] == (0 if selected and not replace else disabled)
            assert cpu.mem_read(other+20, 1)[0] == (0 if selected and replace else 0x7e)


def native(tmp):
    text = (GAME / 'src/game/generated_1D2B10.c').read_text()
    body = text[text.rindex('typedef struct {', 0, text.index('} RegionEvent151A5F70;')):
                text.index('\n}', text.index('void func_151A5F70(')) + 2]
    types = text[text.rindex('typedef struct {', 0, text.index('} RegionSource151A5660;')):
                 text.index('} RegionSource151A5660;') + len('} RegionSource151A5660;')]
    program = """#include <ultra64.h>
#include "cbfd_function_names.h"
#include "structs.h"
""" + types + body + """
static struct { struct260 header; u8 pad[4]; RegionLink151A5F70 link; } record;
static RegionEvent151A5F70 event;
static RegionSource151A5660 source, replacement;
static int calls, error, swap;

void func_151A6068(RegionSource151A5660 *s, u32 p, u8 a, u8 b, u8 c, s32 d) {
    calls++;
    if (s != &source || p != 0x12345678 || a != (record.link.flags & 1) ||
        b != (record.link.flags & 2) || c != 234 || d != 195) error = 1;
    if (swap) {
        record.link.source = &replacement;
        event.value = 789;
    }
}
static int run(void) {
    u8 ids[] = {1, 255, 1, 5};
    int i;
    if ((u8 *)&record.link - (u8 *)&record != 0x28) return 2;
    for (i = 0; i < 65536; i++) {
        int command = (i & 256) ? 0x35 : 0x36;
        int disabled = (i >> 9) & 3;
        int n = ((i >> 11) & 7) - 3;
        int id = (i & 16384) ? 255 : 1;
        int selected = command == 0x35 && disabled == 1 && n >= (id == 255 ? 2 : 1);
        swap = !!(i & 32768);
        calls = 0;
        record.header.pad0[1] = 195;
        record.header.pad0[12] = 234;
        record.link.id = id;
        record.link.parameter = 0x12345678;
        record.link.flags = i;
        record.link.source = &source;
        record.link.value = 0;
        source.disabled = disabled;
        replacement.disabled = 9;
        event.count = n;
        event.ids = ids;
        event.value = 123;
        handleRegionIdEvent(&record.header, (s32)&event, command);
        if (error || calls != selected || record.link.value != (selected ? event.value : 0) ||
            source.disabled != (selected && !swap ? 0 : disabled) ||
            replacement.disabled != (selected && swap ? 0 : 9)) return 1;
    }
    return 0;
}
""" + START
    source, exe = tmp / 'native.c', tmp / 'native'
    for opt in ('-O0', '-O2', '-O3'):
        for old, new, status in [('', '', 0), ('0x35', '0x36', 1),
                                 ('flags & 2', 'flags & 1', 1), ('== 1)', '!= 0)', 1)]:
            source.write_text(program.replace(body, body.replace(old, new)))
            subprocess.run(native_command(opt) + [source, '-o', exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    sections, _ = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))['read_elf'](
        (GAME / 'build/conker.us.elf').read_bytes())
    game = sections['.game'][1]
    data = sections['.game_data'][1]
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert game == rom[0x2d4b0:0x2275e0]
    assert data == rom[0x2275e0:0x2275e0+len(data)]
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify_owner(Path(directory), game)
        native(Path(directory))
    guest(game, data)
    print('62 direct words, 4096 direct and 4096 dispatch cases, 65536 native cases per profile')
