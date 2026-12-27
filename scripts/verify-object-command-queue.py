"""Verify all four object queue slots and exercise the queue as a FIFO."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_object_command_enqueue as enqueue
from tools.tests.test_game_projected_packet_draw import native_command

OWNER = 'src/game/generated_15AA10.c'
SLOTS = {0x1512D560: 41, 0x1512D604: 26, 0x1512D66C: 17, 0x1512D6B0: 15}

HARNESS = """
u8 *D_800DC2B0;
static u8 object[0x400], data[0xB000], expected[0xB000];

static int run(void) {
    D_800DC2B0 = data;
    for (unsigned bank = 0; bank < 256; bank++) {
        object[0x23D] = bank;
        unsigned offset = bank * 0xB0;
        u32 *row = (u32 *)(expected + offset);
        for (unsigned i = 0; i < 20; i++) {
            u32 command = 0x80000000u + bank * 257 + i;
            u32 value = 0x12340000u + i;
            if (!func_1512D6B0(object)) return 1;
            func_1512D560(object, command, (void *)value);
            row[i * 2] = command;
            row[i * 2 + 1] = value;
            row[43] = (i + 1) % 20;
            if (func_1512D6B0(object)) return 2;
            if (func_1512D604(object) != data + offset + i * 8) return 3;
            row[42] = row[43];
            if (!func_1512D6B0(object)) return 4;
            for (unsigned j = 0; j < sizeof(data); j++)
                if (data[j] != expected[j]) return 5;
        }
        *(u32 *)(data + offset + 0xA8) = 17;
        *(u32 *)(data + offset + 0xAC) = 9;
        func_1512D66C(object);
        for (unsigned j = 0; j < sizeof(data); j++)
            if (data[j] != expected[j]) return 6;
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
        assert len(code) == 4 * count and len(refs) == 2
        assert (code, refs) == payload(GAME / obj, name)
        pos = elf_slot_offset(elf, addr, len(code))
        words = bound_blob(code, refs, symbols)
        retail = struct.unpack_from(f'>{count}I', rom, addr - 0x15000000 + 0x2D4B0)
        assert tuple(words) == retail == struct.unpack_from(f'>{count}I', elf, pos)
        if addr == enqueue.source.ENTRY:
            cases = 0
            for memory, args in enqueue.corpus():
                expected = enqueue.reference(memory, args)
                m = enqueue.EnqueueOracle(words, memory, args, 0, addr).run()
                assert (m.memory, m.trace) == expected and not m.calls
                cases += 1
            assert cases == 352
    test = tmp / 'fifo.c'
    test.write_text(source.read_text() + HARNESS)
    for opt in ('-O0', '-O2'):
        exe = tmp / 'fifo'
        subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        test, '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('99 direct words, 8 relocations, 352 guest traces and 5120 native cycles per build passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
