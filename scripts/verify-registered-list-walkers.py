"""Verify both registered callback walkers and their live iterator slots."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from unittest.mock import patch
from tools.tests import game_registered_update_walker_151670c0_oracle as guest
from tools.tests.test_game_projected_packet_draw import native_command

OWNER = 'src/game_1944C0.c'
SLOTS = {0x151670C0: 74, 0x151671E8: 74}

HARNESS = """
struct115 D_8008B4A8[101];
u8 D_800DCE50[0x340];
s8 D_800DD190;
void *D_800DD198[6];
static u32 nodes[2][4];
static unsigned calls, bad, depth, stop;

static void visit(void *p) {
    if (calls > 1 || p != nodes[calls] || (unsigned)D_800DD190 != depth + 1 ||
        D_800DD198[depth + 1] != (calls ? NULL : nodes[1])) bad++;
    calls++;
    ((u32 *)p)[2] = 0;
    if (stop) D_800DD198[depth + 1] = NULL;
}
static void primary(struct102 *p) { visit(p); }
static void secondary(u8 *p) { visit(p); }

static int run(void) {
    for (unsigned which = 0; which < 2; which++)
    for (unsigned row = 0; row < 2; row++)
    for (unsigned col = 0; col < 101; col++)
    for (depth = 0; depth < 5; depth++)
    for (stop = 0; stop < 2; stop++) {
        D_800DD190 = depth;
        calls = 0;
        nodes[0][2] = (u32)nodes[1];
        ((ObjectListRow *)D_800DCE50)[row][col] = (struct102 *)nodes;
        if (which) {
            D_8008B4A8[col].unk4 = secondary;
            func_151671E8();
            D_8008B4A8[col].unk4 = NULL;
        } else {
            D_8008B4A8[col].unk0 = primary;
            func_151670C0();
            D_8008B4A8[col].unk0 = NULL;
        }
        if (bad || calls != 2 - stop || (unsigned)D_800DD190 != depth) return 1;
        ((ObjectListRow *)D_800DCE50)[row][col] = NULL;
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
    for addr, count in SLOTS.items():
        name = f'func_{addr:X}'
        code, refs = payload(raw, name)
        assert len(code) == 4 * count and len(refs) == 8
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        offset = 4 if addr == 0x151671E8 else 0
        seen = set()
        with patch.object(guest, 'ENTRY', addr), patch.object(guest, 'TABLE', guest.TABLE + offset):
            for case in guest.cases():
                expected, calls = guest.reference(case)
                m = guest.Oracle(words, case)
                m.run()
                assert guest.public(m.memory) == expected
                assert [x[:3] for x in m.observed] == calls
                assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:]
                assert m.f[20:] == m.before_f[20:]
                seen.update(m.visits)
        assert all(addr + 4*i in seen for i in range(count))
    test = tmp / 'walk.c'
    text = source.read_text()
    start = text.index('typedef struct102 *ObjectListRow')
    end = text.index('\n}', text.index('void func_151671E8(void) {')) + 2
    test.write_text(text[:text.index('/* Generated')] + text[start:end] + HARNESS)
    for opt in ('-O0', '-O2'):
        exe = tmp / 'walk'
        subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        test, '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('148 direct words, 16 relocations, 192 guest traces and 4040 native walks per build passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
