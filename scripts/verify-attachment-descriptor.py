"""Verify attachment and descriptor matches with Note 1642 and 2264 fixtures."""
from pathlib import Path
import csv
import ast
import inspect
import io
from contextlib import redirect_stdout
import subprocess
import struct
import re
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, function_span
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_attachment_position as attachment
from tools.tests import game_descriptor_record_151a7950_oracle as descriptor
from tools.tests import game_descriptor_record_151a7950_native as native
from tools.tests import game_descriptor_record_151a7950_connected as connected
from tools.tests import game_descriptor_record_151a7950_callers as callers
from tools.tests import game_descriptor_record_151a7950_boundaries as boundaries

GAME = ROOT / 'conker'


def descriptor_native(tmp, source):
    # Reuse the SDK32 provider and reference C from the original test. Its
    # function-only extraction omits RecordBytes and its old stride control
    # expects a semicolon immediately after the multiplication.
    nodes = ast.parse(inspect.getsource(native.main)).body[0].body
    controls, = [ast.literal_eval(n.value) for n in nodes if isinstance(n, ast.Assign)
                 and getattr(n.targets[0], 'id', '') == 'controls']
    assert len(controls) == 9 and controls['end_pointer'] == ('* 24;', '* 20;')
    controls['end_pointer'] = ('* 24];', '* 20];')
    prefix, = [n.value for n in nodes if isinstance(n, ast.Assign)
               and getattr(n.targets[0], 'id', '') == 'code']
    assert isinstance(prefix.op, ast.Add)
    prefix = ast.literal_eval(prefix.left) + ast.literal_eval(prefix.right)
    reference, = [ast.literal_eval(n.value) for n in nodes if isinstance(n, ast.AugAssign)
                  and isinstance(n.value, ast.Constant)]
    first, last = function_span(source, native.p.NAME)
    body = source[first:last]
    start = source.index('typedef u8 RecordBytes[];')
    code = prefix + source[start:first]
    variants = {'selected': body}
    for name, (old, new) in controls.items():
        assert old in body, name
        variants[name] = body.replace(old, new, 1)
    for name, text in variants.items():
        code += text.replace(native.p.NAME, 'test_' + name, 1) + '\n'
    code += reference
    for i, name in enumerate(controls):
        code += f'if (!check(test_{name})) return {20+i};\n'
    code += 'return 0;}\n' + native.START.replace(
        'void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    src = tmp / 'descriptor.c'
    src.write_text(code)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / ('descriptor' + opt)
        subprocess.run(native.native_command(opt) + ['-fno-builtin', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '60 descriptor cases and nine controls passed', flush=True)


def descriptor_checks(obj):
    name = descriptor.p.NAME
    asm = (GAME / 'asm/1D4E00.s').read_text()
    start = asm.index('glabel ' + name + '\n')
    end = asm.index('endlabel ' + name, start) + len('endlabel ' + name)
    local = re.sub(r'(?m)^  jlabel (\S+)', r'  \1:', asm[start:end])
    original = boundaries.assemble('.include "macro.inc"\n.set noat\n.set noreorder\n.set gp=64\n.text\n'
                                   + local + '\n.size ' + name + ',.-' + name + '\n', 'reference')
    assert descriptor.p.payload(obj) == descriptor.p.payload(original)
    prefixes = 0
    for inputs in ((0, 0, 0, 0), (1, -1, 0, 0), (1, 0, 0, 255),
                   (1, 1, 0, 0), (1, 2, 1, 255), (1, 3, 2, 255)):
        case = descriptor.Case(*inputs)
        streams = descriptor.programs()
        full = descriptor.Oracle(streams[0], case)
        full.run()
        for cut in range(full.all_accesses):
            states = []
            for words in streams:
                model = descriptor.Oracle(words, case)
                model.cut = cut
                try:
                    model.run()
                except boundaries.AccessBoundary:
                    states.append((model.memory, model.r, model.f, model.calls, model.trace))
                else:
                    raise AssertionError(('Missing access boundary', cut))
            assert states[0] == states[1] == states[2]
            prefixes += 1
    print(prefixes, 'descriptor fault prefixes passed')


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
        raw = list(bound_blob(*payload(obj, name), symbols))
        linked = list(struct.unpack_from(f'>{count}I', elf, off))
        retail = list(struct.unpack_from(f'>{count}I', rom, start))
        assert raw == linked == retail
        return source, obj, raw, linked, retail

    source, _, raw, linked, retail = compile_slot('F2820', 'func_150C5BD4', 40)
    case = attachment.AttachmentPositionTests()
    case.output, case.rom = tmp, rom
    case.raw, case.fitted, case.truth = raw, linked, retail
    case.cases = list(attachment.corpus())
    case.native_cases = [c for c in case.cases if not c.alias]
    case.receipt = {'native_cases': len(case.native_cases)}
    start = source.index('typedef u8 MatrixBytes[];')
    _, end = function_span(source, attachment.source.FUNCTION)
    with patch.object(attachment.source, 'SELECTED', source[start:end]):
        case.test_02_three_way_complete_states_independent_reference_and_aliases()
        case.test_03_native32_callback_and_effective_compiled_controls()
        case.test_05_callback_inventory_and_complete_original_caller()
        case.test_07_actual_transform_helper_and_original_lower_math()
    print(case.receipt, flush=True)

    source, obj, raw, linked, retail = compile_slot('1D4E00', 'func_151A7950', 80)
    with patch.object(descriptor.p, 'out', tmp), \
            patch.object(descriptor, 'programs', return_value=(retail, raw, linked)):
        descriptor_checks(obj)
        # Historical fixture reports label private runs unconditionally.
        # Report their measured counts alongside the live object check.
        with redirect_stdout(io.StringIO()):
            guest = descriptor.main()
            helpers = connected.main()
            sites = callers.main()
        assert guest['retail_words_visited'] == 80 and guest['cases'] == 120
        assert helpers['cases'] == 40
        assert sites['first_call_cases'] == sites['second_call_cases'] == 12
        print('Descriptor matched 80 words, 120 guest, 40 helper and 24 caller cases.')
        descriptor_native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
