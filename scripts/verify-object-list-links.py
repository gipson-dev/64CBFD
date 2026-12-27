"""Verify object list insertion, removal and column transfers."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn import mips_const as reg
from tools.tests.test_game_projected_packet_draw import native_command

OWNER = 'src/game_1944C0.c'
SLOTS = {0x15168A2C: 8, 0x15168A4C: 20, 0x15168A9C: 29, 0x15168B10: 13}


def exercise(programs):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x200000)
    for addr, blob in programs.items():
        cpu.mem_write(addr, blob)
    stop, stack = 0x15001000, 0x300000
    table, base = 0xDCE50, 0x200000

    def call(addr, node, col):
        cpu.reg_write(reg.UC_MIPS_REG_A0, node)
        cpu.reg_write(reg.UC_MIPS_REG_A1, col)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.emu_start(addr, stop, count=180)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack

    for row in range(2):
        for col in range(104):
            heads = bytearray(0x340)
            nodes = bytearray([0xA5] * 48)
            for i in range(4):
                nodes[12*i+1] = row
            cpu.mem_write(table, bytes(heads))
            cpu.mem_write(base, bytes(nodes))

            def check():
                assert cpu.mem_read(table, len(heads)) == heads
                assert cpu.mem_read(base, len(nodes)) == nodes

            def head(index, value):
                struct.pack_into('>I', heads, row*416 + index*4, value)

            def links(i, index, prev, nxt):
                nodes[i*12] = index
                struct.pack_into('>II', nodes, i*12+4, prev, nxt)

            a, b, c, d = (base + i*12 for i in range(4))
            other = (col + 1) % 104
            for i, index, prev_head in [(0, col, 0), (1, col, a), (2, col, b), (3, other, 0)]:
                ptr = base + i*12
                call(0x15168A4C, ptr, index)
                links(i, index, 0, prev_head)
                if prev_head:
                    struct.pack_into('>I', nodes, prev_head-base+4, ptr)
                head(index, ptr)
                check()
            call(0x15168B10, b, other)
            links(2, col, 0, a)
            links(0, col, c, 0)
            links(1, other, 0, d)
            links(3, other, b, 0)
            head(other, b)
            check()
            call(0x15168A9C, c, 0)
            head(col, a)
            links(0, col, 0, 0)
            check()
            call(0x15168A2C, a, 0)
            head(col, 0)
            head(0, a)
            links(0, 0, 0, b if other == 0 else 0)
            if other == 0:
                links(1, 0, a, d)
            check()


HARNESS = """
u8 D_800DCE50[0x340];
static ListNode a, b, c;

static int run(void) {
    for (int row = 0; row < 2; row++)
    for (int col = 0; col < 104; col++) {
        ListNode **slots = ((ListRow *)D_800DCE50)[row];
        int dest = (col + 1) % 104;
        a.row = b.row = c.row = row;
        func_15168A4C(&a, col);
        func_15168A4C(&b, col);
        func_15168A4C(&c, col);
        if (slots[col] != &c || c.prev || c.next != &b || b.prev != &c ||
            b.next != &a || a.prev != &b || a.next) return 1;
        func_15168B10((s32)&b, dest);
        if (c.next != &a || a.prev != &c || b.index != dest ||
            slots[dest] != &b || b.prev || b.next) return 2;
        func_15168A9C(&a);
        if (c.next) return 3;
        func_15168A9C(&c);
        func_15168A2C((s32)&b);
        if (slots[0] != &b || b.index || b.prev || b.next) return 4;
        func_15168A9C(&b);
        for (int i = 0; i < 0x340; i++) if (D_800DCE50[i]) return 5;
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
        assert len(code) == 4 * count and len(refs) == (1 if count == 8 else 2)
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        programs[addr] = struct.pack(f'>{count}I', *words)
    exercise(programs)
    test = tmp / 'list.c'
    text = source.read_text()
    types = text[text.index('typedef struct ListNode {'):text.index('\n', text.index('ListRow[104];'))]
    start = text.index('void func_15168A2C(s32 arg0) {')
    end = text.index('\n}', text.index('void func_15168B10(s32 address')) + 2
    test.write_text(text[:text.index('/* Generated')] + types + '\n' + text[start:end] + HARNESS)
    for opt in ('-O0', '-O2'):
        exe = tmp / 'list'
        subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        test, '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('70 direct words, 7 relocations, 208 guest sequences and 208 native sequences per build passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
