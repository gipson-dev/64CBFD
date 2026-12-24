"""Verify animation commands 119 and 16 share one retail progress slot."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
                               UC_MIPS_REG_PC, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT / 'conker'
ENTRY, NOOP = 0x1506D2E8, 0x1506D4EC
HARNESS = """
static struct127 owner, target;
static struct108 camera;
static s16 coordinates[8];
static s32 table[256];
static s32 i, calls, failed;
struct127 *D_800D154C = &owner;
s32 D_800D1580, *D_800D2104 = table;
f32 D_80099D44 = -1.25f;

s32 func_15083E0C(u8 id) {
    if (id != (i & 255)) failed=1;
    calls++;
    return i & 1 ? 7 : -1;
}
struct127 *func_1505EEF4(s32 key) {
    if (key != (i & 1 ? 7 : -1)) failed=2;
    calls++;
    return key == -1 ? NULL : &target;
}
void func_151A3390(u8 *actor, u8 channel) {
    if (actor != (u8 *)&target || channel != 255) failed=3;
    calls++;
}
void func_1505A184(u16 heading, f32 radius, f32 pitch, f32 *x, f32 *z, f32 *y) {
    if (heading != owner.unk7A || radius != 5000 || pitch != (i & 256 ? -12 : 0)) failed=4;
    *x = -0.25f; *z = 7.5f; *y = 2.0f;
    calls++;
}

int run(void) {
    owner.camera=&camera; camera.unk780=3;
    owner.x_position=-4.5f; owner.z_position=5; owner.y_position=1;
    for (i=0; i<1024; i++) {
        calls=0;
        D_800D1580=i & 511;
        owner.unk7A=(u16)(i*197);
        target.unk13F=(u8)(i>>1);
        table[target.unk13F]=(s32)coordinates;
        target.unk65=42; target.unk218=(void *)&owner;
        target.unk232=9; target.y_position=11;
        func_1506D4EC();
        if (calls || target.unk232 != 9) return 5;
        func_1506D2E8();
        if (failed || calls != (i & 1 ? 4 : 2)) return 6;
        if (!(i & 1)) {
            if (target.unk65!=42 || target.unk232!=9) return 7;
            continue;
        }
        if (target.unk65 || target.unk218 || target.unk76!=owner.unk7A ||
            target.unk78!=owner.unk7A || target.unk7A!=owner.unk7A ||
            coordinates[4]!=-4 || coordinates[5]!=3 || coordinates[6]!=12) return 8;
        if (target.xz_scale!=target.y_scale) return 9;
        if (i & 256) {
            if (target.unk232!=4 || target.xz_scale!=0.25f || target.y_position!=71) return 10;
        } else if (target.unk232!=2 || target.xz_scale!=0.5f || target.xz_velocity!=-15 ||
                   target.y_velocity!=34 || target.gravity!=-1.25f || target.y_position!=11) return 11;
    }
    return 0;
}
"""


def guest(rom):
    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x200000)
    vm.mem_map(0x15000000, 0x200000)
    vm.mem_write(0x15000000, rom[0x2D4B0:0x2275E0])
    vm.mem_write(0x82B20, rom[0x2275E0:0x255880])
    owner, target, camera = 0x80100000, 0x80110000, 0x80120000
    events, state, stack = 0x80140000, 0x80150000, 0x801F0000
    table, coords = 0x80160000, 0x80170000
    helpers = [0x15083E0C, 0x1505EEF4, 0x151A3390, 0x1505A184]

    def put(p, fmt, *args):
        vm.mem_write(p & 0x1FFFFFFF, struct.pack('>'+fmt, *args))

    def get(p, size):
        return bytes(vm.mem_read(p & 0x1FFFFFFF, size))

    def stub(cpu, pc, size, user):
        a, b, c, d = [cpu.reg_read(UC_MIPS_REG_A0+j) for j in range(4)]
        calls.append(pc)
        if pc == helpers[0]:
            assert a == i & 255
            cpu.reg_write(UC_MIPS_REG_V0, 7 if i & 1 else 0xFFFFFFFF)
        elif pc == helpers[1]:
            assert a == (7 if i & 1 else 0xFFFFFFFF)
            cpu.reg_write(UC_MIPS_REG_V0, target if i & 1 else 0)
        elif pc == helpers[2]:
            assert (a, b) == (target, 255)
        else:
            assert a == heading
            assert struct.pack('>II', b, c) == struct.pack('>ff', 5000, -12 if i & 256 else 0)
            z, y = struct.unpack('>II', get(cpu.reg_read(UC_MIPS_REG_SP)+16, 8))
            for ptr, value in ((d, -0.25), (z, 7.5), (y, 2)):
                put(ptr, 'f', value)

    for pc in helpers:
        put(pc, 'II', 0x03E00008, 0)
        vm.hook_add(UC_HOOK_CODE, stub, begin=pc, end=pc)
    put(0xD154C, 'I', owner)
    put(0xD2104, 'I', table)
    put(camera+0x780, 'f', 3)
    put(0x99D44, 'f', -1.25)
    for i in range(1024):
        heading = (i*197) & 65535
        idx = (i >> 1) & 255
        for command in (16, 119):
            via = bool(i & 512)
            calls = []
            vm.mem_write(owner & 0x1FFFFFFF, bytes(812))
            put(owner+0x14, 'fff', -4.5, 1, 5)
            put(owner+0x7A, 'H', heading)
            put(owner+0x318, 'I', camera)
            put(owner+0x1C4, 'I', events)
            put(owner+0x2D0, 'I', state)
            put(events, 'fxxxBIf', 0, command, i & 511, 999)
            put(0xD1580, 'I', 0 if via else i & 511)
            put(table+idx*4, 'I', coords)
            expected = bytearray([0xAA]*812)
            expected[0x13F] = idx
            vm.mem_write(target & 0x1FFFFFFF, bytes(expected))
            vm.mem_write(coords & 0x1FFFFFFF, bytes(16))
            for j, arg in enumerate((owner, 0x3F800000, 0)):
                vm.reg_write(UC_MIPS_REG_A0+j, arg)
            vm.reg_write(UC_MIPS_REG_SP, stack)
            vm.reg_write(UC_MIPS_REG_RA, 0x15001000)
            vm.emu_start(0x1506AD30 if via else (NOOP if command == 16 else ENTRY),
                         0x15001000, count=1500)
            assert vm.reg_read(UC_MIPS_REG_SP) == stack and vm.reg_read(UC_MIPS_REG_PC) == 0x15001000
            if via:
                assert get(owner+0x138, 1) == b'\x01'
            assert calls == ([] if command == 16 else helpers if i & 1 else helpers[:2])
            xyz = bytes(16)
            if command == 119 and i & 1:
                xyz = struct.pack('>8xhhh2x', -4, 3, 12)
                struct.pack_into('>3H', expected, 0x76, heading, heading, heading)
                expected[0x65] = 0
                expected[0x218:0x21C] = bytes(4)
                expected[0x232] = 4 if i & 256 else 2
                scale = 0.25 if i & 256 else 0.5
                struct.pack_into('>ff', expected, 0x14C, scale, scale)
                if i & 256:
                    struct.pack_into('>f', expected, 0x18, 71)
                else:
                    struct.pack_into('>ff', expected, 0x20, 34, -1.25)
                    struct.pack_into('>f', expected, 0x3C, -15)
            assert get(target, 812) == expected and get(coords, 16) == xyz, (command, i)


def verify(private=None):
    rom = (C/'conker.us.bin').read_bytes()
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    obj = private/'game_981E0.o' if private else C/'build/src/game_981E0.c.o'
    src = private/'game_981E0.c' if private else C/'src/game_981E0.c'
    for command, entry in ((16, NOOP), (119, ENTRY)):
        addr = 0x800863FC + command*4
        pos = elf_slot_offset(elf, addr, 4)
        assert elf[pos:pos+4] == struct.pack('>I', entry)
        assert struct.unpack_from('>I', rom, addr-0x7FE5B540)[0] == entry
    pos = elf_slot_offset(elf, ENTRY, 524)
    off = ENTRY-0x15000000+0x2D4B0
    assert elf[pos:pos+524] == rom[off:off+524]
    with tempfile.TemporaryDirectory(dir=C/'build') as temp:
        tmp = Path(temp)
        if private:
            raw = Path(str(obj)+'.compact')
        else:
            dry = subprocess.check_output(['make', '-nB', obj.relative_to(C)], cwd=C, text=True)
            cmd = shlex.split(next(l for l in dry.splitlines() if l.startswith('../ido')))
            raw = tmp/'event.o'
            cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
            subprocess.run(cmd, cwd=C, check=True)
        info = parse_object(raw)[1]
        name, tail = 'func_1506D2E8', 'func_1506D4EC'
        assert info[tail]['value'] - info[name]['value'] == NOOP - ENTRY
        body, refs = payload(raw, name)
        noop, other = payload(raw, tail)
        assert len(body) == 516 and noop == bytes.fromhex('03e0000800000000') and not other
        assert len(refs) == 20 and (body+noop, refs) == payload(obj, name)
        source = src.read_text()
        body = source[source.index('/* Command 119 releases'):source.index('void func_1506D4F4(void) {')]
        test = tmp/'native.c'
        test.write_text('#include <ultra64.h>\n#include "functions.h"\n#include "variables.h"\n'
                        + HARNESS.split('int run(void)')[0] + body + 'int run(void)'
                        + HARNESS.split('int run(void)')[1] + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', test, '-o', tmp/'native'],
                           cwd=ROOT, check=True)
            subprocess.run([tmp/'native'], check=True)
    guest(rom)
    print('Both entries verified, 2048 MIPS calls and 1024 callback pairs per SDK32 profile')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
