"""Check both unguarded dependency walkers and the callers consuming them."""
import itertools
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_recursive_dependency_readiness_oracle as ready
from tools.tests import game_dependency_visit_mark_oracle as visit
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = 'build/src/game/generated_C9EC0.c.o'
TARGETS = [('func_1509CBD4', 192, 5), ('func_1509CE64', 196, 4)]


def guest(tmp):
    check_compiler({OBJ: TARGETS})
    obj = GAME / OBJ
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()

    def image(entry, offset, size):
        pos = elf_slot_offset(elf, entry, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return list(struct.unpack_from(f'>{size//4}I', rom, offset))

    rec = image(ready.ENTRY, 0xCA084, 192)
    walk = image(visit.source.ENTRY, 0xCA314, 196)
    for (name, _, _), words in zip(TARGETS, (rec, walk)):
        assert bound_blob(*payload(obj, name), elf_order=True) == words
    for n, case in enumerate(ready.corpus(), 1):
        machine = ready.Oracle(rec, ready.fixture(case), case).run()
        assert (machine.r[2], machine.calls) == ready.reference(case), case
    print('Readiness', n, flush=True)

    # The historical caller harness expects a selected object and a guarded copy.
    # Both paths now execute the same independently verified compiler payload.
    shutil.copyfile(obj, tmp / 'selected.o')
    with patch.object(ready.source, 'BUILD', tmp), patch.object(
            ready.source, 'normalized_payload', lambda code, refs: (code, refs)):
        report = ready.caller_checks(GAME.parent, tmp)
        assert report['current_caller_equals_original_208bytes']
        assert report['connected_cases'] == 576

    cases = [visit.Case(values=values, mode=m, phase=p) for values, m, p in itertools.product(
        ((), (0,), (1, 7, 8), (2, 2, 2), (255, 256, 32767, 32768, 65534)), range(16), (0, 8))]
    cases.extend(visit.Case(seed=i) for i in range(256))
    cases.extend(visit.Case(alias=a, mode=m) for a in (1, 2, 3) for m in range(16))
    seen = set()
    for case in cases:
        initial, pointer = visit.fixture(case)
        wanted, calls = visit.reference(initial, pointer, case)
        cpu = visit.VisitOracle(walk, initial, case, pointer=pointer).run()
        assert (visit.public(cpu.memory), cpu.calls) == (visit.public(wanted), calls)
        seen.update(cpu.visits)
    assert set(range(visit.source.ENTRY, visit.source.ENTRY+196, 4)) <= seen
    parent = image(visit.source.PARENT, 0xCA164, 64)
    wrapper = image(visit.WRAPPER, 0xCA144, 32)
    connected = {base+4*i: w for base, words in ((visit.source.ENTRY, walk),
                 (visit.source.PARENT, parent)) for i, w in enumerate(words)}
    graphs = [{0: []}, {0: [1, 2], 1: [3], 2: [3, 1], 3: []},
              {0: [1, 1, 2], 1: [], 2: []}, {i: [i+1] for i in range(8)} | {8: []}]
    for graph, seed, phase, entry in itertools.product(
            graphs, (0, 1, 128, 255), (0, 8), (visit.source.PARENT, visit.WRAPPER)):
        initial, case = visit.graph_fixture(graph, seed, phase)
        wanted, calls = visit.graph_reference(initial, 0)
        body = wrapper if entry == visit.WRAPPER else parent
        if entry == visit.WRAPPER:
            calls.insert(0, (visit.source.PARENT, (0,)))
        cpu = visit.VisitOracle(body, initial, case, entry, connected=connected, arguments=(0,)).run()
        assert (visit.public(cpu.memory), cpu.calls) == (visit.public(wanted), calls)
    print('Visitor', len(cases), 'connected', len(graphs)*16)


def native(tmp):
    src = (GAME / 'src/game/generated_C9EC0.c').read_text()
    test = """#include <ultra64.h>
s32 D_8008743C[5*4];
u8 D_800D2E70[65536], bits[8192], other[8192], *D_800D2E4C;
static u16 children[4][3] = {{1,2,65535},{3,65535},{65535},{65535}};
static u16 list[2];
static s32 arg;
static void change(s32 i) {
    arg = i;
    list[0] = i + 1;
    D_800D2E4C = other;
}
"""
    for signature in ['s32 func_1509CBD4(s32 index) {', 'void func_1509CE64(u16 *dependency, void (*visit)(s32)) {']:
        test += src[src.index(signature):].split('\n}', 1)[0] + '\n}\n'
    test += """
static int run(void) {
    s32 i;
    for (i = 0; i < 4; ++i) *(u16 **)&D_8008743C[5*i] = children[i];
    D_800D2E4C = bits;
    for (i = 0; i < 256; ++i) {
        bits[0] = i;
        if (func_1509CBD4(0) != ((i & 14) == 14)) return 1;
    }
    for (i = 0; i < 65535; ++i) {
        list[0] = i;
        list[1] = 65535;
        arg = -1;
        D_800D2E4C = bits;
        other[(i+1)>>3] = 0;
        func_1509CE64(list, change);
        if (arg != i || D_800D2E70[i+1] != 3) return 2;
        if (other[(i+1)>>3] != (1 << ((i+1)&7))) return 3;
    }
    return 0;
}
""" + START
    path = tmp / 'walk.c'
    path.write_text(test)
    exe = tmp / 'walk'
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        path, '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('Native cases per profile', 256+65535)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        native(Path(directory))
        guest(Path(directory))
