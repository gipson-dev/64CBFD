"""Verify both direct ring matches using the Note 1155 and 2709 fixtures."""
from pathlib import Path
import csv
import shutil
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, function_span
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import test_game_wrapped_record_step_match as step
from tools.tests import game_particle_ring_tick_150b40e8_guest as guest
from tools.tests import game_particle_ring_tick_150b40e8_callers as callers
from tools.tests import game_particle_ring_tick_150b40e8_native as native

GAME = ROOT / 'conker'


def native_ring(tmp, source):
    # Note 2709 predates recovery of the trailing auxiliary fields. Use the
    # current definitions and pin the original fields read by the callback.
    from inspect import getsource
    import ast
    import subprocess

    tree = ast.parse(getsource(native.main))
    fixtures = {node.targets[0].id: ast.literal_eval(node.value) for node in ast.walk(tree)
                if isinstance(node, ast.Assign) and isinstance(node.targets[0], ast.Name)
                and node.targets[0].id in ('harness', 'flags')}
    controls, = [ast.literal_eval(loop.iter) for loop in ast.walk(tree)
                 if isinstance(loop, ast.For) and isinstance(loop.iter, ast.List)]
    assert len(controls) == 7
    start = source.index('typedef struct {\n    ParticlePosition150B3F5C position;\n    ParticlePosition150B3F5C velocity;')
    first, end = function_span(source, 'func_150B40E8')
    header = """typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef short s16; typedef unsigned int u32;
typedef int s32; typedef float f32;
typedef struct { f32 x, y, z; } ParticlePosition150B3F5C;
""" + source[start:first] + """
s32 func_150B40E8(ParticleRingOwner150B40E8 *);
#define FIELD(T, F, O) _Static_assert(__builtin_offsetof(T, F) == O, #F)
_Static_assert(sizeof(ParticleRingOwner150B40E8) == 156, "owner");
_Static_assert(sizeof(ParticleRingRecord150B40E8) == 36, "record");
_Static_assert(sizeof(ParticleRingAux150B40E8) == 88, "aux");
FIELD(ParticleRingOwner150B40E8, referencePosition, 84);
FIELD(ParticleRingOwner150B40E8, records, 148);
FIELD(ParticleRingRecord150B40E8, lifetime, 30);
FIELD(ParticleRingAux150B40E8, verticalAcceleration, 12);
FIELD(ParticleRingAux150B40E8, flags, 28);
FIELD(ParticleRingAux150B40E8, extentRate, 40);
"""
    driver = tmp / 'driver.c'
    target = tmp / 'target.c'
    exe = tmp / 'ring'
    driver.write_text(header + fixtures['harness'])
    body = source[first:end]

    def run(code, opt, status):
        target.write_text(header + code)
        subprocess.run([*fixtures['flags'], opt, target, driver, '-o', exe], check=True)
        assert subprocess.run([exe], timeout=30, capture_output=True).returncode == status

    for opt in ('-O0', '-O2', '-O3'):
        run(body, opt, 0)
    for label, old, new in controls:
        assert body.count(old) == 1, label
        run(body.replace(old, new), '-O2', 42)
    print('Particle ring native cases and seven controls passed.', flush=True)


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        guarded = {row[1] for row in csv.reader(stream)}

    def compile_slot(unit, name, count):
        assert name not in guarded
        source = (sources / ('generated_' + unit + '.c')).read_text()
        obj, _ = compile_owner(ROOT, tmp, source, name)
        address = int(name[5:], 16)
        assert symbols[name] == address
        start = address - 0x15000000 + 0x2D4B0
        off = elf_slot_offset(elf, address, count * 4)
        raw = list(guest.bound_blob(*guest.payload(obj, name), symbols))
        linked = list(struct.unpack_from(f'>{count}I', elf, off))
        retail = list(struct.unpack_from(f'>{count}I', rom, start))
        assert raw == linked == retail
        return source, obj, raw, linked, retail

    source, obj, *_ = compile_slot('E1280', 'func_150B40E8', 107)
    shutil.copyfile(obj, tmp / 'selected-owner.o')
    for name in ('original-target.o', 'normalized-target.o', 'qualified-owner/generic.o',
                 'qualified-owner/generated.o', 'func_15147740-original.s'):
        (tmp / name).parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(guest.o / name, tmp / name)
    baseline = tmp / 'baseline/conker/build/conker.us.elf'
    baseline.parent.mkdir(parents=True)
    baseline.write_bytes(elf)
    with patch.object(guest, 'o', tmp), patch.object(callers, 'o', tmp):
        native_ring(tmp, source)
        callers.main()
        guest.main()

    case = step.GameWrappedRecordStepMatchTests()
    motion = tmp / 'motion'
    motion.mkdir()
    case.root, case.out, case.path = ROOT, motion, motion
    source, _, case.raw, case.words, case.retail = compile_slot('175250', 'func_15148AF4', 44)
    assert step.screen.DECLARATIONS in source
    start = source.index('typedef MotionRecord15148AF4 RingRecords')
    _, end = function_span(source, 'func_15148AF4')
    with patch.object(step.screen, 'SELECTED', source[start:end]):
        case.test_07_actual_native32_all_head_count_bytes_and_float_rounding()
    case.test_08_actual_timer_payload_leaf_connection_and_table_identity()
    case.test_03_zero_count_cycles_and_missing_public_bytes()
    case.test_02_full_byte_metadata_float_samples_and_complete_loop()
    for report in sorted(motion.glob('*.json')):
        print(report.stem, report.read_text().strip())


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
