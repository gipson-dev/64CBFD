"""Check the unguarded animation node factory against retail and native C."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_animation_node_constructor_match as node

UNIT = 'src/game/generated_5D2C0.c'
TARGET = 'build/' + UNIT + '.o'
NAME = 'func_15030AF4'


def rebases(test, tmp, raw, refs):
    from tools.experiments.alternative_source_draft_word_screen import emit_function

    class Layout(node.GameAnimationNodeConstructorMatchTests):
        out = tmp

    asm = (GAME / 'asm/5D2C0.s').read_text()
    body = asm.split('glabel ' + NAME, 1)[1].split('endlabel ' + NAME, 1)[0]
    original = ('.text\n.set noat\n.set noreorder\n.globl ' + NAME +
                '\n.type ' + NAME + ',@function\n' + NAME + ':\n' + body +
                '\n.size ' + NAME + ',.-' + NAME + '\n')
    for label, text in [('original', original), ('selected', None), ('fitted', None)]:
        if text is None:
            code, bindings = (raw, refs) if label == 'selected' else payload(GAME / TARGET, NAME)
            text, missing = emit_function(code, dict(value=0, size=608), bindings,
                                          NAME, node.screen.recovery.SYMBOLS)
            assert not missing
        path = tmp / (label + '.s')
        path.write_text(text)
        subprocess.run(['mips-linux-gnu-as', '-EB', '-mtune=vr4300', '-march=vr4300',
                        '-mabi=32', '-I', GAME / 'include', '-o', path.with_suffix('.o'), path],
                       check=True)
        assert payload(path.with_suffix('.o'), NAME) == (raw, refs)
    test.link = Layout.link
    test.test_04_independent_HI_LO_and_all_four_callback_rebases()


def replay(tmp, source, ledger):
    with ledger.open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, source.relative_to(GAME)], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 608 and len(refs) == 13
    assert (raw, refs) == payload(GAME / TARGET, NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == node.screen.ENTRY
    assert all(symbols[n] == value for n, value in node.screen.recovery.SYMBOLS.items())

    def linked(addr, size):
        at = elf_slot_offset(elf, addr, size)
        return elf[at:at+size]

    def retail(addr, count):
        offset = addr - 0x15000000 + 0x2D4B0
        data = linked(addr, count * 4)
        assert data == rom[offset:offset+len(data)]
        return list(struct.unpack(f'>{count}I', data))

    test = node.GameAnimationNodeConstructorMatchTests()
    test.out = tmp
    test.original = retail(node.screen.ENTRY, 152)
    test.raw = list(bound_blob(raw, refs, symbols))
    assert test.raw == test.original
    test.fitted = test.raw
    test.caller = retail(node.constructor.screen.ENTRY, 89)
    test.setup = retail(node.SETUP, 113)
    test.setup_data = {}
    for address, size in ((node.action.screen.TABLE, 220), (node.action.LOW, 8)):
        test.setup_data.update(enumerate(linked(address, size), address))
    # Use NodeOracle's modeled status and cleanup hooks. Their former three-word
    # stubs no longer describe the linked routines.
    test.stubs = {}
    test.assets = {}
    start, vram, end, _ = node.load_game_data_layout(GAME)

    def asset(addr, size):
        off = start + addr - vram
        assert start <= off and off + size <= end
        data = linked(addr, size)
        assert data == rom[off:off+size]
        return data

    for animation in (5, 6, 7, 10, 11, 0x17, 0x23, 0x44):
        addr = node.constructor.descriptor_address(animation)
        descriptor = asset(addr, 8)
        records = struct.unpack_from('>I', descriptor)[0]
        data = asset(records, descriptor[4] * 16)
        assert all(kind in (1, 2) for kind in data[3::16])
        test.assets[animation] = addr, descriptor, records, data

    def report(label, **results):
        if label == 'connected':
            results.pop('actual_initialize_cleanup_zero_stubs', None)
            results['modeled_initialization_and_cleanup'] = True
        print(label, results, flush=True)

    test.receipt = report
    rebases(test, tmp, raw, refs)
    text = source.read_text()
    begin = text.index('u8 *func_15030AF4(')
    body = text[begin:text.index('\n}', begin)+2]
    for opt in ('-O0', '-O2', '-O3'):
        assert test.run_native('node' + opt, node.NATIVE_PREFIX + body + node.NATIVE_RUNNER, opt) == (0, '')
    for label, old, new in [('mode', 'mode == 4', '(u8)mode == 4'),
                            ('duration', '= 0xFFFF;', '= 0;')]:
        assert old in body
        bad = node.NATIVE_PREFIX + body.replace(old, new) + node.NATIVE_RUNNER
        assert test.run_native(label, bad)[0] != 0
    print('Three native profiles and two controls passed', flush=True)
    test.test_03_private_aliases_fired_faults_and_NULL_boundaries()
    test.test_08_actual_complete_constructor_and_ROM_descriptors()
    test.test_10_actual_action_consumer_all_kinds_and_independent_public_effects()
    test.test_02_widths_lists_allocations_rollback_and_callback_mutations()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        replay(Path(folder), GAME / UNIT, GAME / 'retail_word_patches.us.csv')
