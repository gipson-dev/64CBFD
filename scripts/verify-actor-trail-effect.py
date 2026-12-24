"""Verify the actor trail callback against the US image and guest models."""
import csv
import shlex
import struct
import subprocess
import tempfile
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_owner_effect_descriptor_oracle as oracle
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from itertools import product


C = ROOT / 'conker'
SOURCE = 'src/game/actor_trail_effect.c'
HARNESS = """
static struct127 owner, source;
static int stage, change, error;
void func_151B01B8(u8 *a, u8 *b) {
    if (stage++ || a != (u8 *)&owner || b != (u8 *)&source) error = 1;
    if (change & 1) source.id++;
}
u8 *func_151B09BC(u8 *a, u8 *b, s16 duration, u8 channel, s32 context) {
    if (stage++ != 1 || a != (u8 *)&owner || b != (u8 *)&source ||
        duration != 1000 || channel != 255 || context) error = 2;
    if (change & 2) source.id++;
    return a;
}
void *func_151AF270(u8 *a, u8 selector, s32 category) {
    if (stage++ != 2 || a != (u8 *)&source || selector != 255 || category != 1) error = 3;
    return a;
}
static int run(void) {
    int id;
    for (id = 0; id < 256; id++) for (change = 0; change < 4; change++) {
        u8 context = 23;
        stage = 0;
        source.id = id;
        func_15194794(&owner, &source, &context);
        if (error || context != 23 || stage != 2 + (source.id < 5)) return 4;
    }
    return 0;
}
"""


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    obj = private/'generated_1C1150.o' if private else C/'build/src/game/generated_1C1150.c.o'
    name = 'func_15194794'
    base = 'jtbl_800A82BC_game'
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        assert all(row['function'] != name for row in csv.DictReader(ledger))
    data, refs = payload(obj, name)
    assert len(data) == 124 and syms[base] == 0x800A82BC
    with tempfile.TemporaryDirectory(dir=C/'build', prefix='trail-') as scratch:
        tmp = Path(scratch)
        src = private/'actor_trail_effect.c' if private else C/SOURCE
        if private:
            raw = Path(str(obj)+'.actor_trail_effect.compact')
        else:
            dry = subprocess.check_output(['make', '-nB', obj.relative_to(C)], cwd=C, text=True)
            line, = [line for line in dry.splitlines() if line.startswith('../ido/') and SOURCE in line]
            cmd = shlex.split(line.split(' && ')[0])
            raw = tmp/'trail.o'
            cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
            subprocess.run(cmd, cwd=C, check=True)
        body, original = payload(raw, name)
        translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                      for i, rows in original.items()}
        assert body == data and list(translated.items()) == list(refs.items())
        pool = sections(raw)
        assert list(struct.iter_unpack('>II', pool['.rel.rodata'][1])) == [(i, 258) for i in range(0, 20, 4)]
        assert struct.unpack_from('>5I', pool['.rodata'][1]) == (96,)*5
        test = tmp/'test.c'
        test.write_text(src.read_text()+HARNESS+START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', '-Wno-unused-parameter',
                           test, '-o', tmp/'native'], cwd=ROOT, check=True)
            subprocess.run([tmp/'native'], check=True)
    words = bound_blob(data, refs, syms, elf_order=True)
    pos = elf_slot_offset(elf, oracle.PARENT, 124)
    assert struct.pack('>31I', *words) == elf[pos:pos+124] == rom[oracle.PARENT_ROM:oracle.PARENT_ROM+124]
    table = elf_slot_offset(elf, syms[base], 20)
    assert elf[table:table+20] == struct.pack('>5I', *([oracle.PARENT+96]*5)) == rom[0x24CD7C:0x24CD90]
    for addr, size, call in [(0x15074E80, 104, 0x1C), (0x150750C4, 152, 0x44)]:
        i = elf_slot_offset(elf, addr, size)
        off = addr-0x15000000+0x2D4B0
        assert elf[i:i+size] == rom[off:off+size]
        assert struct.unpack_from('>I', elf, i+call)[0] == 0x0D4651E5
    desc = struct.unpack_from('>50I', elf, elf_slot_offset(elf, oracle.source.ENTRY, 200))
    seen = set()
    for state, change, outcome, phase in product(range(256), range(2), range(2), (0, 8)):
        c = oracle.Case(state=state, state_effect=change, outcome=outcome, phase=phase, effect=1)
        m, expected = oracle.caller_machine(rom, desc, c)
        m.run()
        assert (oracle.public(m.memory), m.calls, m.r[2], m.packets) == (oracle.public(expected[0]), *expected[1:])
        seen.update(m.visits)
    assert set(range(oracle.PARENT, oracle.PARENT+124, 4)) <= seen
    print('31 words, two callers, 2048 guest cases and 1024 native cases per profile passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
