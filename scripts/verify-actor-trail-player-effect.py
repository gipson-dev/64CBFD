"""Check the actor trail callback, its five switch entries and timed player effect."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import game_actor_trail_player_effect_15194810_guest as guest
from tools.tests import game_actor_trail_player_effect_15194810_callers as callers
from tools.tests import game_actor_trail_player_effect_15194810_connected as connected
from tools.tests import game_actor_trail_player_effect_15194810_native as native

GAME = ROOT / 'conker'
NAME = 'func_15194810'
OWNER = 'build/src/game/generated_1C1150.c.o'
SOURCE = 'src/game/actor_trail_player_effect.c'
TABLE = 'jtbl_800A82D0'


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as ledger:
        assert all(row['function'] != NAME for row in csv.DictReader(ledger))
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    command, = [shlex.split(step) for line in plan.splitlines() for step in line.split(' && ')
                if step.startswith('../ido/') and step.endswith(' ' + SOURCE)]
    assert f'--literal-object {TABLE}={command[-2]}' in plan
    raw = tmp / 'effect.o'
    subprocess.run([*command[:-2], raw, SOURCE], cwd=GAME, check=True)
    code, refs = guest.payload(raw, NAME)
    fitted, bindings = guest.payload(GAME / OWNER, NAME)
    assert code == fitted and len(code) == 464 and len(refs) == 12
    assert refs[60] == [('R_MIPS_HI16', '.rodata')]
    assert refs[68] == [('R_MIPS_LO16', '.rodata')]
    translated = {i: [(t, TABLE if name == '.rodata' else name) for t, name in rows]
                  for i, rows in refs.items()}
    assert list(translated.items()) == list(bindings.items())
    pool = sections(raw)
    assert list(struct.iter_unpack('>II', pool['.rel.rodata'][1])) == [(i, 258) for i in range(0, 20, 4)]
    assert struct.unpack_from('>5I', pool['.rodata'][1]) == (80,) * 5

    image = GAME / 'build/conker.us.elf'
    elf = image.read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    lookup = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert lookup[TABLE] == guest.TABLE and lookup[NAME] == guest.ENTRY
    start = elf_slot_offset(elf, guest.ENTRY, 464)
    assert elf[start:start+464] == rom[guest.ROM:guest.ROM+464]
    offset = elf_slot_offset(elf, guest.TABLE, 20)
    data = guest.TABLE - 0x80082B20 + 0x2275E0
    assert elf[offset:offset+20] == rom[data:data+20] == struct.pack('>5I', *([guest.ENTRY + 80] * 5))
    streams = [guest.bound_blob(code, translated, lookup), guest.bound_blob(fitted, bindings, lookup),
               list(struct.unpack_from('>116I', rom, guest.ROM))]
    assert streams[0] == streams[1] == streams[2]

    baseline = tmp / 'baseline/conker/build/conker.us.elf'
    baseline.parent.mkdir(parents=True)
    baseline.symlink_to(image)
    # The legacy reports' source_installed field tracks their frozen source snapshot.
    # Supply current streams in place of the historical seven-guard snapshot.
    with patch.object(guest, 'programs', return_value=streams), patch.object(guest, 'out', tmp), \
            patch.object(callers, 'out', tmp), patch.object(connected, 'out', tmp):
        assert guest.main()['covered_words'] == 116
        assert callers.main()['source_actor_context_ABI']
        assert connected.main()['covered_rng_words'] == 18

    source = (GAME / SOURCE).read_text()
    harness = native.HARNESS.replace('s32 channel,s32 context', 'u32 channel,s32 context')
    start = native.START.replace('void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    variants = [('base', source), ('kind', source.replace('    case 0x53:', '')),
                ('height', source.replace('+ 95.0f', '+ 94.0f')),
                ('duration', source.replace('% 0xBU', '% 0xAU')),
                ('level', source.replace('effect.level = 8', 'effect.level = 9')),
                ('range', source.replace('trail.scaleRange = D_800A82E8', 'trail.scaleRange = D_800A82E4')),
                ('radius', source.replace('trail.radiusBase = 5.0f', 'trail.radiusBase = 0.0f')),
                ('signed', source.replace('func_150ADA20() % 0xBU', '(s32)func_150ADA20() % 11')),
                ('limit', source.replace('case 4:', 'case 5:'))]
    capture = '        position.x = *(f32 *)(actor + 0x14);'
    variants.append(('late', source.replace(capture, '').replace('trail.position = position;',
                     capture + '\n            trail.position = position;')))
    support = native.PRE[native.PRE.index('#define offsetof'):native.PRE.index('s32 func_150ADA20')]
    src, exe = tmp / 'test.c', tmp / 'test'
    for name, body in variants:
        assert name == 'base' or body != source
        src.write_text(body + support + harness + start)
        for opt in (['-O0', '-O2', '-O3'] if name == 'base' else ['-O2']):
            command = native.native_command(opt) + ['-mstackrealign', '-fstrict-aliasing',
                                                    '-Wno-unused-parameter', src, '-o', exe]
            subprocess.run(command, cwd=ROOT, check=True)
            result = subprocess.run([exe], timeout=15)
            assert result.returncode in ((0,) if name == 'base' else (1, 2)), (name, result.returncode)
    print('SDK32 passed at three optimization levels, nine controls rejected')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
