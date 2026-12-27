"""Verify both display list relocation policies and the connected resource helper."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from unicorn import UC_HOOK_MEM_WRITE, Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn import mips_const as reg
from tools.tests.test_game_projected_packet_draw import native_command

OWNER = 'src/game_1944C0.c'
SLOTS = {0x15168E34: 8, 0x15168E54: 45, 0x15168F08: 31}


def exercise(programs):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x200000)
    for addr, blob in programs.items():
        cpu.mem_write(addr, blob)
    stop, stack, data = 0x15001000, 0x300000, 0x200000
    writes = []

    def record(uc, access, addr, size, value, context):
        if not stack - 56 <= addr < stack:
            writes.append((addr - data, size, value & 0xffffffff))

    cpu.hook_add(UC_HOOK_MEM_WRITE, record)
    for entry in (0x15168E54, 0x15168F08):
        for code in range(256):
            for selector in (13, 14, 15):
                for base in (0, 0x7ffffff0, 0x80000000, 0xffffffff):
                    commands = [(code, selector, 0x00ffffff), (1, 0, 0xf0000011),
                                (0xdc, 14, 0x01000023), (1, 0, 0x80000010),
                                (0xdf, 0, 0x12345678), (1, 0, 0x1234)]
                    expected = bytearray().join(struct.pack('>BBBBI', op, 3, 5, arg, word)
                                                for op, arg, word in commands)
                    cpu.mem_write(data, bytes(expected))
                    stores = []
                    for i, (op, arg, word) in enumerate(commands):
                        if op == 0xdf:
                            break
                        if op != 1 and (op != 0xdc or arg != 14):
                            continue
                        pos = 8*i + 4
                        if entry == 0x15168F08:
                            word &= 0xffffff
                            stores.append((pos, 4, word))
                        elif word & 0x0f000000:
                            continue
                        word = (word + base) & 0xffffffff
                        struct.pack_into('>I', expected, pos, word)
                        stores.append((pos, 4, word))
                    writes.clear()
                    cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
                    cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
                    cpu.reg_write(reg.UC_MIPS_REG_A0, data)
                    cpu.reg_write(reg.UC_MIPS_REG_A1, base)
                    cpu.emu_start(entry, stop, count=400)
                    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
                    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
                    assert writes == stores and cpu.mem_read(data, len(expected)) == expected


HARNESS = """
static int run(void) {
    if (sizeof(ResourceCommand) != 8) return 1;
    for (int op = 0; op < 256; op++)
    for (int sel = 0; sel < 256; sel++)
    for (int pass = 0; pass < 2; pass++) {
        u32 base = 0x80000010u;
        u32 word = pass ? 0xff123456u : 0x80000001u;
        ResourceCommand list[] = {
            {(s8)op, {7, 9}, sel, word}, {-33, {0, 0}, 0, 0}, {1, {0, 0}, 0, 42}
        };
        int match = op == 1 || (op == 220 && sel == 14);
        func_15168E54(list, (void *)base);
        if ((u32)list[0].address != (match && !pass ? word + base : word)) return 2;
        if (list[1].address || list[2].address != 42) return 3;
        list[0].address = word;
        func_15168F08((s8 *)list, (s32)base);
        if ((u32)list[0].address != (match ? (word & 0xffffff) + base : word)) return 4;
        if (list[1].address || list[2].address != 42) return 5;
    }
    return 0;
}
void _start(void) {
    int status = run();
    __asm__ volatile("int $0x80"::"a"(1),"b"(status):"memory");
    __builtin_unreachable();
}
"""


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        names = {f'func_{addr:X}' for addr in SLOTS}
        assert names.isdisjoint(r['function'] for r in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'selected-final.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf)}
    programs = {}
    for addr, count in SLOTS.items():
        name = f'func_{addr:X}'
        code, refs = payload(raw, name)
        assert len(code) == 4 * count and len(refs) == int(count == 45)
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        programs[addr] = struct.pack(f'>{count}I', *words)
    exercise(programs)
    test = tmp / 'list.c'
    text = source.read_text()
    end = text.index('#undef RESOURCE_COMMAND_AT') + len('#undef RESOURCE_COMMAND_AT')
    start = text.rindex('typedef struct {', 0, text.index('} ResourceCommand;'))
    test.write_text(text[:text.index('/* Generated')] + text[start:end] + '\n' + HARNESS)
    for opt in ('-O0', '-O2'):
        exe = tmp / 'list'
        subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        test, '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('84 direct words, 1 relocation, 6144 guest traces and 131072 native pairs per build passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
