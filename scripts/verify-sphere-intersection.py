"""Replay the sphere intersection schedule against US code and synthetic geometry."""
import ast
import csv
import inspect
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_sphere_callee_allocation_match as model

GAME = ROOT / 'conker'
OWNER = 'build/src/game_16EE20.c.o'
NAME = 'func_151452C4'
ENTRY = 0x151452C4
PARENT = 0x151451F0
DOT = 0x15144A74


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert len(rows) == 1
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {OWNER}.compact ' in line]
    raw = tmp / 'sphere.o'
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fit, bindings = payload(GAME / OWNER, NAME)
    assert len(code) == len(fit) == 504 and refs == bindings and len(refs) == 1
    trial, fitted = (list(bound_blob(blob, refs)) for blob in (code, fit))
    changed = {4*i for i in range(126) if trial[i] != fitted[i]}
    assert changed == {0x78} == {int(row['offset'], 0) for row in rows}
    assert trial[30] == 0x46004282 and fitted[30] == 0x46080282
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()

    def words(addr, n):
        off = addr - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, addr, n*4)
        assert elf[pos:pos+n*4] == rom[off:off+n*4]
        return list(struct.unpack_from(f'>{n}I', rom, off))

    case = model.GameSphereCalleeAllocationMatchTests()
    case.retail = words(ENTRY, 126)
    assert fitted == case.retail
    case.trial, case.normalized = trial, fitted
    case.connected = dict(zip(range(DOT, DOT+52, 4), words(DOT, 13)))
    case.coverage = set()
    # The live compiler output already follows the retail instruction schedule.
    with patch.object(model.screen, 'SCHEDULE', {}):
        case.test_external_aliases_now_include_complete_private_memory_and_write_order()
        case.test_private_output_windows_and_incoming_homes_have_layout_specific_results()
        case.test_varied_finite_origins_directions_and_external_aliases()
    print('3724 guest cases, full sphere and dot product coverage', flush=True)

    parent = words(PARENT, (ENTRY-PARENT)//4)
    for center, radius, layout, phase in itertools.product(
            model.CENTERS, (0.0, 0.25, 1.0, -1.0, 2.0, 8.0), range(13), (0, 8)):
        memory, args = model.fixture(center, radius, 4.0, layout, phase)
        results = []
        for body in (trial, case.retail):
            connected = case.connected.copy()
            connected.update(zip(range(ENTRY, ENTRY+504, 4), body))
            m = model.SphereOracle(parent, memory, args, connected, phase, entry=PARENT)
            m.run()
            assert ENTRY in m.visits
            results.append((m.r[2], m.memory, m.calls))
        assert results[0] == results[1]
    print('1404 caller comparisons', flush=True)

    # Extract the independent fixture around the historical function placeholder.
    tree = ast.parse(inspect.getsource(model))
    expr, = [node.value for node in ast.walk(tree) if isinstance(node, ast.Assign)
             and ast.unparse(node.targets[0]) == 'cls.fixture']
    assert ast.unparse(expr.left.right) == 'screen.SELECTED'
    live = (GAME / cmd[-1]).read_text()
    begin = live.rindex('s32 ' + NAME + '(')
    body = live[begin:live.index('\n}', begin)+2]
    case.fixture = ast.literal_eval(expr.left.left) + body + ast.literal_eval(expr.right)
    case.path = tmp
    case.test_native_32bit_finite_geometry_external_aliases_and_full_storage()
    # Repeat the same fixture at the other optimization levels and verify
    # that changes to the hit calculation and output writes are detected.
    path, = tmp.glob('*.c')
    original = path.read_text()
    flags = ['cc', '-m32', '-std=c99', '-fno-strict-aliasing', '-msse2', '-mfpmath=sse',
             '-mstackrealign', '-ffreestanding', '-nostdlib', '-static', '-fno-pie',
             '-no-pie', '-fno-stack-protector', '-ffp-contract=off']
    exe = tmp / 'sphere-test'
    for old, new in [('', ''), ('projection - root;', 'projection + root;'),
                     ('*secondDistance = second;', '*secondDistance = first;'),
                     ('radiusSquared < perpendicularSquared', 'radiusSquared <= perpendicularSquared')]:
        if old:
            assert original.count(old) == 1
        path.write_text(original.replace(old, new))
        for opt in (['-O2'] if old else ['-O0', '-O3']):
            subprocess.run([*flags, opt, path, '-o', exe], check=True)
            result = subprocess.run([exe], timeout=15)
            assert result.returncode in ((1, 2) if old else (0,)), (old, result.returncode)
    print('6318 native 32-bit cases per profile and three controls rejected')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
