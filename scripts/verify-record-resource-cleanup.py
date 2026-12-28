"""Verify the release callback, sound key and final resource lookup at 0x151904BC."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, RELEASE, STOP, DROP = 0x151904BC, 0x1516972C, 0x1000FD38, 0x151D2B4C
NAME = 'func_151904BC'
OWNER = 'src/game/generated_1BA1D0.c'


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    record, stack, end = 0x20000, 0x21800, 0x22000
    cpu.mem_map(record, 0x3000)
    for address in (ENTRY, RELEASE, STOP, DROP):
        cpu.mem_map(address & ~4095, 4096)
        cpu.mem_write(address, struct.pack('>II', 0x03E00008, 0))
    cpu.mem_write(ENTRY, code)

    def put(offset, value):
        cpu.mem_write(record + offset, struct.pack('>I', value))

    def hook(machine, pc, size, user):
        if pc == ENTRY + 16 and change:
            put(0x84, record + 0x200)
        if pc not in (RELEASE, STOP, DROP):
            return
        assert machine.reg_read(reg.UC_MIPS_REG_SP) == stack - 32
        args = [machine.reg_read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                                             reg.UC_MIPS_REG_A2)]
        calls.append((pc, *args[:3 if pc == STOP else 1]))
        if pc == RELEASE:
            put(0x10, key ^ 0xffffffff)
        if pc == STOP:
            put(0x78, index + 1)
        for r in range(2, 16):
            machine.reg_write(reg.UC_MIPS_REG_0 + r, 0xdead0000 + r)

    cpu.hook_add(UC_HOOK_CODE, hook)
    for link, change, key, index in itertools.product((0, record + 0x100), (0, 1),
                                                       (0, 1, 0x80000000, 0xffffffff), range(8)):
        calls = []
        put(0x84, link)
        put(0x10, key)
        put(0x78, index)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, end)
        cpu.reg_write(reg.UC_MIPS_REG_A0, record)
        cpu.emu_start(ENTRY, end, count=64)
        expected = [(RELEASE, record + 0x200 if change else link)] if link else []
        expected.append((STOP, 0x1518E298, record, key ^ 0xffffffff if link else key))
        expected.append((DROP, index + 1))
        assert calls == expected
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end


def verify(tmp):
    obj = 'build/' + OWNER + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    assert f'--function-object {NAME}={obj}.branch.compact' in plan
    assert f'--function-object func_151918BC={obj}.paired.compact' in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {obj}.branch.compact ' in line]
    assert '-Wab,-no_branch_target' in cmd
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', OWNER], cwd=GAME, check=True)
    code, refs = payload(tmp / 'owner.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == NAME]
    assert [int(row['offset'], 0) for row in rows] == [40, 44, 48]
    words = list(struct.unpack('>23I', code))
    assert words[4:6] == [0x11c00005, 0]
    assert words[10:13] == [0x8ca60010, 0x24af0030, 0x3c040000]
    words[10:13] = [words[12], words[10], words[11]]
    assert struct.pack('>23I', *words) == fitted
    moved = dict(refs)
    moved[40] = moved.pop(48)
    assert moved == bindings and len(refs) == 5
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert struct.unpack_from('>I', rom, 0x234720)[0] == ENTRY
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    off = elf_slot_offset(elf, ENTRY, 92)
    linked = struct.pack('>23I', *bound_blob(fitted, bindings))
    assert linked == elf[off:off + 92] == rom[0x1bd96c:0x1bd96c + 92]
    guest(linked)
    guest(struct.pack('>23I', *bound_blob(code, refs)))
    print('128 cases each on direct IDO and retail, three setup guards, five relocations')


HARNESS = r"""
#include <ultra64.h>
typedef void struct102;
static u32 storage[40];
static u8 *base = (u8 *)storage;
static int phase, bad, present;
static u32 key, index;
static s32 func_1518E298(u8 *a, s32 b, s32 c, s32 d) { return 0; }
static void func_1516972C(struct102 *link) {
    if (phase || link != storage + 38) bad = 1;
    storage[4] = ~key;
    phase++;
}
static void func_1000FD38(s32 (*callback)(u8 *, s32, s32, s32), u8 *owner, s32 soundKey) {
    if (callback != func_1518E298 || owner != base || phase != present ||
        (u32)soundKey != (present ? ~key : key)) bad = 1;
    storage[30] = index + 1;
    phase++;
}
static void func_151D2B4C(s32 resource) {
    if (phase != present + 1 || (u32)resource != index + 1) bad = 1;
    phase++;
}
"""
RUN = r"""
int run(void) {
    u32 keys[] = {0, 1, 0x80000000, 0xffffffff};
    for (present = 0; present < 2; present++)
        for (int i = 0; i < 4; i++)
            for (index = 0; index < 8; index++) {
                phase = 0;
                storage[4] = key = keys[i];
                storage[30] = index;
                *(u8 **)(base + 0x84) = present ? (u8 *)(storage + 38) : NULL;
                func_151904BC(base);
                if (bad || phase != present + 2) return 1;
            }
    return 0;
}
"""


def native(tmp):
    text = (GAME / OWNER).read_text()
    start = text.index('void func_151904BC(')
    body = text[start:text.index('\n}', start) + 2]
    src, exe = tmp / 'release.c', tmp / 'release'
    src.write_text(HARNESS + body + RUN + START)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', '-mstackrealign', src,
                       '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('64 native cases per profile passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
        native(Path(folder))
