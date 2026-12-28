"""Check the shared owner release and forwarding paths through the US dispatcher."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

PARENT, TABLE = 0x15149434, 0x8008A8D8
REMOVE, FORWARD = 0x1516972C, 0x15149514


def compiler(tmp, unit, name, retail):
    obj = 'build/'+unit+'.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+obj+'.compact ' in line]
    assert '-O2' in cmd and '--function-object '+name+'=' not in plan
    subprocess.run(cmd[:-2]+[tmp/'raw.o', cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(tmp/'raw.o', name)
    target, bindings = payload(GAME/obj, name)
    assert refs == bindings == {88: [('R_MIPS_26', 'func_1516972C')],
                                116: [('R_MIPS_26', 'func_15149514')]}
    assert len(code) == len(target) == 140
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == name]
    diff = [(i, x, y) for i, (x, y) in enumerate(zip(struct.unpack('>35I', code),
                                                    struct.unpack('>35I', target))) if x != y]
    assert [i for i, x, y in diff] == list(range(12, 18))
    assert diff == [(int(r['offset'], 0)//4, int(r['expected'], 0),
                     int(r['replacement'], 0)) for r in rows]

    def bind(body):
        result = bytearray(body)
        for at, address in [(88, REMOVE), (116, FORWARD)]:
            assert struct.unpack_from('>I', body, at)[0] == 0x0C000000
            struct.pack_into('>I', result, at, 0x0C000000 | ((address >> 2) & 0x3FFFFFF))
        return bytes(result)

    assert bind(target) == retail
    return bind(code)


def guest(parent, table, slot, entry, code, command):
    obj, owner, sp, stop = 0x80100000, 0x80120000, 0x801F0000, 0x151FFF00
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(PARENT, parent)
    cpu.mem_write(TABLE & 0x1FFFFFFF, table)
    cpu.mem_write(entry, code)
    cpu.mem_write(0x100013, bytes([slot]))
    calls = []
    write, read = cpu.reg_write, cpu.reg_read

    def enter(machine, pc, size, data):
        args = [read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        stack = read(reg.UC_MIPS_REG_SP)
        fifth = int.from_bytes(cpu.mem_read((stack+16) & 0x1FFFFFFF, 4), 'big')
        calls.append([pc, args[0]] if pc == REMOVE else [pc, *args, fifth])

    for helper in (REMOVE, FORWARD):
        cpu.mem_write(helper, bytes.fromhex('03e0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, enter, begin=helper, end=helper)
    cpu.mem_unmap(0x121000, 0x1000)
    for event in range(256):
        for mode in range(4):
            calls.clear()
            cpu.mem_write(0x100028, struct.pack('>IB', 0x80000001, 255))
            cpu.mem_write(0x120000, struct.pack('>IB', 0x80000000 | (mode & 1),
                                               255 if mode & 2 else 0))
            source = owner if event == command else 0x60000000
            if event == command and mode == 1:
                # The ID lies on an unmapped page. Pointer equality must short-circuit.
                source = 0x80120FFC
                cpu.mem_write(0x120FFC, struct.pack('>I', 0x80000001))
            before = cpu.mem_read(0x100000, 80)
            write(reg.UC_MIPS_REG_RA, stop)
            write(reg.UC_MIPS_REG_SP, sp)
            write(reg.UC_MIPS_REG_A0, obj)
            write(reg.UC_MIPS_REG_A1, source)
            write(reg.UC_MIPS_REG_A2, event | 0xAB000000)
            cpu.emu_start(PARENT, stop, count=100)
            assert read(reg.UC_MIPS_REG_PC) == stop and read(reg.UC_MIPS_REG_SP) == sp
            assert cpu.mem_read(0x100000, 80) == before
            if event == command:
                assert calls == ([[REMOVE, obj]] if mode else [])
            else:
                assert calls == [[FORWARD, source, event, obj+40, obj+44, obj]]


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
static struct { struct260 header; s32 pad, word; u8 id; } object;
static struct { s32 word; u8 id; } packet;
static int calls, eventCode;
void func_1516972C(struct102 *ptr) {
    calls += ptr == (struct102 *)&object ? 1 : 100;
}
void func_15149514(s32 src, u8 event, s32 word, s32 id, s32 obj) {
    calls += src == (s32)&packet && event == eventCode && word == (s32)&object.word &&
             id == (s32)&object.id && obj == (s32)&object ? 2 : 100;
}
@body
static int run(void) {
    void (*handler)(struct260 *, s32, u8) = @name;
    object.word = -1;
    object.id = 255;
    for (eventCode = 0; eventCode < 256; eventCode++) {
        for (int i = 0; i < 4; i++) {
            packet.word = i & 1 ? -1 : 42;
            packet.id = i & 2 ? 255 : 0;
            calls = 0;
            handler(&object.header, (s32)&packet, eventCode);
            if (calls != (eventCode == @command ? !!i : 2)) return 1;
        }
    }
    return 0;
}
"""


def native(tmp, unit, name, command):
    src = (GAME/unit).read_text()
    start = src.index('void '+name+'(')
    body = src[start:src.index('\n}', start)+2]
    code = DRIVER.replace('@name', name).replace('@command', str(command))+START
    path, exe = tmp/'test.c', tmp/'test'
    for variant, status in [(body, 0), (body.replace(' || ', ' && '), 1),
                            (body.replace('target + 4', 'target + 3'), 1),
                            (body.replace(f'0x{command:02X}', '0xFF'), 1)]:
        path.write_text(code.replace('@body', variant))
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == status


def verify(tmp):
    rom = (GAME/'conker.us.bin').read_bytes()
    elf = (GAME/'build/conker.us.elf').read_bytes()

    def image(addr, offset, size):
        at = elf_slot_offset(elf, addr, size)
        assert elf[at:at+size] == rom[offset:offset+size]
        return rom[offset:offset+size]

    parent = image(PARENT, PARENT-0x14FD2B50, 92)
    table = image(TABLE, 0x22F398, 74*4)
    for owner, entry, slot, command in [('12D630', 0x15100230, 59, 0x48),
                                         ('124260', 0x150F7310, 55, 0x3E)]:
        name = f'func_{entry:08X}'
        unit = f'src/game/generated_{owner}.c'
        assert struct.unpack_from('>I', table, slot*4)[0] == entry
        assert rom.count(struct.pack('>I', entry)) == 1
        retail = image(entry, entry-0x14FD2B50, 140)
        for code in (retail, compiler(tmp, unit, name, retail)):
            guest(parent, table, slot, entry, code, command)
        native(tmp, unit, name, command)
        print(name, '1024 cases per MIPS stream and SDK32 profile, three controls')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
