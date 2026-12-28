"""Replay the actor and positioned emitter presets from fresh compiler output."""
import csv
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from types import SimpleNamespace
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools import experiments
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import function_span

GAME = ROOT / 'conker'


def compile_owner(tmp, unit, name, words, refs, paths):
    owner = f'build/src/game/generated_{unit}.c.o'
    plan = subprocess.check_output(['make', '-Bn', owner], cwd=GAME, text=True)
    cmd, = [shlex.split(s) for s in plan.splitlines() if f' -o {owner}.compact ' in s]
    raw, fitted, original = [tmp / path for path in paths]
    for path in (raw, fitted, original):
        path.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    shutil.copyfile(GAME / owner, fitted)
    asm = (GAME / f'asm/{unit}.s').read_text()
    body = asm.split('glabel ' + name + '\n', 1)[1].split('endlabel ' + name, 1)[0]
    text = (f'.set noreorder\n.set noat\n.text\n.globl {name}\n.type {name}, @function\n'
            f'{name}:\n{body}\n.size {name}, .-{name}\n')
    subprocess.run(['mips-linux-gnu-as', '-EB', '-march=vr4300', '-mabi=32', '-o', original, '-'],
                   input=text, text=True, check=True)
    code, bindings = payload(raw, name)
    assert (code, bindings) == payload(fitted, name) == payload(original, name)
    assert len(code) == words * 4 and len(bindings) == refs
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    entry = int(name[5:], 16)
    pos = elf_slot_offset(elf, entry, len(code))
    start = entry - 0x15000000 + 0x2D4B0
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert elf[pos:pos+len(code)] == rom[start:start+len(code)] == struct.pack(
        f'>{words}I', *bound_blob(code, bindings, symbols))
    return GAME / cmd[-1]


def positioned(tmp):
    owner = compile_owner(tmp, '113D60', 'func_150E75A0', 76, 3,
                          ['qualified-owner.o', 'qualified-padded.o', 'retail-reference.o'])
    shutil.copyfile(owner, tmp / 'final-owner.c')
    from tools.experiments import game_positioned_emitter_150e75a0_match as setup
    with patch.object(setup, 'BUILD', tmp):
        from tools.tests import game_positioned_emitter_150e75a0_native as native
        from tools.tests import game_positioned_emitter_150e75a0_oracle as guest
        from tools.tests import game_positioned_emitter_150e75a0_caller as caller
    native.main()
    guest.main()
    caller.main()


def actor(tmp):
    name = 'func_150BFFE0'
    owner = compile_owner(tmp, 'EC420', name, 127, 14,
                          ['selected-final/candidate.o', 'qualified-owner/generated_EC420.c.o', 'original-target.o'])
    source = owner.read_text()
    lo, hi = function_span(source, name)
    start = source.rindex('typedef struct { f32 x, y, z; } EmissionPositionEC420;', 0, lo)
    (tmp / 'selected-final/declarations.c').write_text(source[start:lo])
    (tmp / 'selected-final/body.c').write_text(source[lo:hi])
    elf = tmp / 'baseline/conker/build/conker.us.elf'
    elf.parent.mkdir(parents=True)
    shutil.copyfile(GAME / 'build/conker.us.elf', elf)
    context = SimpleNamespace(ROOT=ROOT, OUT=tmp, installed=lambda: owner.read_text() == source)
    with patch.object(experiments, 'game_actor_emission_preset_150bffe0_match', context, create=True):
        from tools.tests import game_actor_emission_preset_150bffe0_guest as guest
        from tools.tests import game_actor_emission_preset_150bffe0_native as native
    native.main()
    report = guest.main()
    assert report['raw_trace_differences_observed'] == 0 and not report['unexecuted_target_words']
    faults = guest.faults()
    assert faults['raw_private_prefix_differences'] == 0
    print(faults)
    print(guest.callers())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        positioned(Path(folder) / 'positioned')
        actor(Path(folder) / 'actor')
