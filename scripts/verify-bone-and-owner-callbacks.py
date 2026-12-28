"""Exercise current guard-free Game callbacks against retail and native models."""
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_matrix_clear_match as matrix
from tools.tests import test_game_linked_owner_effect_match as link


def check(tmp, owner, entry, length):
    unit = 'src/game/generated_'+owner+'.c'
    name = f'func_{entry:08X}'
    target = 'build/'+unit+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o '+target+'.paired.compact ' in line]
    obj = tmp/(name+'.o')
    subprocess.run(cmd[:-2]+[obj, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, name)
    assert (code, refs) == payload(GAME/target, name)
    assert len(code) == length*4 and name not in (GAME/'retail_word_patches.us.csv').read_text()
    words = list(bound_blob(code, refs, symbols, elf_order=True))
    at = elf_slot_offset(elf, entry, len(code))
    offset = entry - 0x14FD2B50
    truth = list(struct.unpack_from(f'>{length}I', rom, offset))
    assert words == truth and elf[at:at+len(code)] == rom[offset:offset+len(code)]
    source = (GAME/unit).read_text()
    i = source.index('void '+name+'(')
    return words, truth, source[i:source.index('\n}', i)+2]


def bones(tmp):
    case = matrix.GameActorMatrixClearMatchTests()
    case.out = tmp
    at = elf_slot_offset(elf, matrix.JUMP_TABLE, 256)
    case.jump_table = elf[at:at+256]
    case.words, case.retail, body = check(tmp, '61490', matrix.screen.ENTRY, 48)
    case.raw = case.words
    case.receipt = lambda label, **data: print(label, data)
    # The old fixture remapped registers in the unguarded stream. All three now agree.
    with patch.object(matrix, 'registers', lambda model, raw: model.r):
        case.test_02_guest_signed_clamp_all_types_mutations_aliases_and_full_storage()
    connected = dict(zip(range(matrix.screen.ENTRY, matrix.screen.ENTRY+192, 4), case.words))
    for address, size in [(matrix.PROVIDER, 100), (matrix.CALLER, 108)]:
        at = elf_slot_offset(elf, address, size)
        offset = address - 0x14FD2B50
        assert elf[at:at+size] == rom[offset:offset+size]
    connected.update(zip(range(matrix.PROVIDER, matrix.PROVIDER+100, 4),
                         struct.unpack_from('>25I', rom, 0x5AFD0)))
    caller = list(struct.unpack_from('>27I', rom, 0x61C98))
    for disabled, mode, phase in itertools.product((0, 1, 255), range(6), (0, 8)):
        memory = case.connected_fixture(disabled, mode)
        expected, calls = case.connected_reference(memory)
        model = matrix.ClearOracle(caller, memory, phase=phase, entry=matrix.CALLER,
                                   connected=connected).run()
        assert matrix.external(model.memory) == matrix.external(expected) and model.calls == calls
    for profile in ('-O0', '-O2'):
        assert case.run_native('bones', case.native_source(body), profile) == (0, '')
    for old, new in [('row < 3', 'row < 4'), ('offset < 12', 'offset < 16')]:
        assert case.run_native('negative', case.native_source(body.replace(old, new)))[0] in (1, 2, 3)


def effect(tmp):
    case = link.LinkedOwnerEffectTests()
    case.words, case.truth, body = check(tmp, '1BA1D0', link.source.ENTRY, 49)
    case.raw = case.words
    case.receipt = {}
    case.rom = rom
    case.values = {'conker/build/conker.us.elf': elf}
    case.test_02_guest_gates_lifetimes_aliases_and_saved_release()
    case.test_03_complete_original_dispatcher_and_factory_helper()
    print(case.receipt['guest']['cases'], case.receipt['caller']['original_parent_cases'])
    with patch.object(link.source, 'SELECTED', body):
        controls = link.controls()
        controls['wrong_payload'] = body.replace('(struct185 *)payload,', '(struct185 *)(payload + 4),')
        assert body not in controls.values()
        with patch.object(link, 'controls', return_value=controls):
            unit = tmp/'effect.c'
            unit.write_text('typedef unsigned char struct185; typedef void struct102;\n'+link.native_harness())
    for profile in ('-O0', '-O2', '-O3'):
        exe = tmp/'effect'
        subprocess.run([*link.native_command(profile, True), '-mstackrealign', unit, '-o', exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)


if __name__ == '__main__':
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        effect(Path(folder))
        bones(Path(folder))
    print('Verified 97 direct IDO words, caller paths and native callbacks')
