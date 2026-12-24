"""Check the owner phase callbacks, countdown and lookup against the US ROM."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.tests import game_owner_phase_pair_oracle as pair
from tools.tests import game_owner_phase_state_oracle as state

GAME = ROOT / 'conker'
def verify(tmp):
    source = (GAME / 'src/game/generated_135D00.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    obj, _ = compile_owner(ROOT, tmp, source, 'func_15108BC0')
    text, symbols, refs = parse_object(obj)
    addresses = {**pair.symbols(), **state.symbols(), 'D_800BE9E4': pair.TICKS,
                 'D_800C35EA': pair.GATE, 'D_800C3958': pair.TABLEPTR}
    functions = {}
    for entry, length in [(0x15108AB4, 51), (pair.TIMER, 16), (pair.VALUE, 30), (0x15108C38, 59)]:
        name = f'func_{entry:X}'
        assert name not in guards
        i = symbols[name]['value']
        size = 4*length
        assert symbols[name]['size'] == size
        relocations = {k-i: v for k, v in refs.items() if i <= k < i+size}
        words = bound_blob(text[i:i+size], relocations, addresses)
        at = elf_slot_offset(elf, entry, size)
        start = entry-0x15000000+0x2D4B0
        assert struct.pack(f'>{length}I', *words) == elf[at:at+size] == rom[start:start+size]
        functions[entry] = words

    # Connect the original 41-word dispatcher and all four helper bodies.
    for slot, model in enumerate((pair, state)):
        entry = model.source.ENTRY
        assert struct.unpack_from('>I', rom, 0x22E6D8+slot*4)[0] == entry
        count = 0
        cases = itertools.product((-128, 0, 256), (-2, 0, 4, 999), (0, 1, 255),
                                  ((0, 1), (1, 1), (3, 1), (0x80000000, 1)))
        for offset, index, gate, (timer, ticks) in cases:
            c = model.Case(offset=offset, index=index, gate=gate, timer=timer, ticks=ticks)
            if slot:
                c = model.Case(**{**vars(c), 'flag': count % 2})
            machine, wanted = model.caller_machine(rom, functions[entry], c, index=slot, real=True)
            machine.run()
            assert (model.public(machine.memory), machine.calls) == wanted, c
            assert model.TIMER in machine.visits and model.VALUE in machine.visits
            count += 1
        print(hex(entry), count, 'connected guest cases passed', flush=True)
    native(tmp, source)


def native(tmp, source):
    unit, exe = tmp / 'phase.c', tmp / 'phase'
    code = """
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
u8 D_800C35EA, *D_800C3958;
s32 D_800BE9E4;
f32 D_800BE9A4 = 1;
f32 D_800A2470 = 1, D_800A2474 = 2, D_800A2478 = 3, D_800A247C = 4;
f32 D_800A2480 = 5, D_800A2484 = 6, D_800A2488 = 7, D_800A248C = 8;
f32 func_15144B68(f32 v) { return v; }
f32 sinf(f32 v) { return v; }
void func_15108B80(u8 *);
void func_15108BC0(u8 *);
"""
    typedef = source.index('typedef u8 OwnerBytes135D00')
    code += source[typedef:source.index(';', typedef)+1] + '\n'
    start = source.index('s32 func_15108AB4(')
    code += source[start:source.index('\n}', source.index('s32 func_15108C38(', start))+2]
    code += """
static int run(void) {
    static union { u8 bytes[768]; u32 align; } owner;
    static TableEntry15108BC0 table[7];
    int indices[] = {-2, 0, 4, 999};
    int timers[] = {0, 1, 3, (-2147483647-1)};
    int slot, i, j, gate, off, flag;
    if (sizeof(table[0]) != 68) return 1;
    for (i=0; i<7; ++i) table[i].value = 10.0f + i;
    D_800C3958 = (u8 *)&table[2];
    D_800BE9E4 = 1;
    for (slot=0; slot<2; ++slot)
    for (off=-128; off<=256; off+=128)
    for (i=0; i<4; ++i)
    for (j=0; j<4; ++j)
    for (gate=0; gate<256; ++gate)
    for (flag=0; flag<2; ++flag) {
        u8 *p = owner.bytes;
        u8 *q = p + (off + 0xF8);
        int idx = indices[i], timer = timers[j], result;
        *(s32 *)(p+0x50) = off;
        p[0x12] = 7;
        *(f32 *)(q+8) = *(f32 *)(q+12) = 0;
        *(s32 *)(q+20) = idx;
        *(s32 *)(q+28) = timer;
        q[32] = flag;
        D_800C35EA = gate;
        result = slot ? func_15108C38(p) : func_15108AB4(p);
        if (idx != 999) {
            timer = j == 3 ? 2147483647 : timer-1;
            if (timer < 0) idx = 999;
        }
        if (result != 1 || *(s32 *)(q+20) != idx || *(s32 *)(q+28) != timer) return 2;
        if (*(f32 *)(q+16) != (idx == 999 || gate != 1 ? 226.0f : 12.0f + idx)) return 3;
        if (p[0x12] != (slot ? (flag ? 4 : 2) : 7)) return 4;
        if (*(f32 *)q != (slot ? 35 : 3) || *(f32 *)(q+4) != (slot ? 48 : 8)) return 5;
    }
    return 0;
}
"""
    unit.write_text(code + START.replace(
        'void _start', '__attribute__((force_align_arg_pointer)) void _start'))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), '-fno-strict-aliasing', unit, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '65536 native cases passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
