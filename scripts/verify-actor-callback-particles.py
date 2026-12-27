"""Check actor and callback particle IDO outputs, parent calls and SDK32 behavior."""
import csv
import itertools
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_callback_particle_151b7328_models as callback
from tools.tests import game_callback_particle_151b7328_caller as callback_parent
from tools.tests import game_callback_particle_151b7328_native as callback_native
from tools.tests import game_particle_packet_151b7144_models as actor
from tools.tests import game_particle_packet_151b7144_caller as actor_parent
from tools.tests import game_particle_packet_151b7144_native as actor_native

UNIT = 'src/game/generated_1E37D0.c'
TARGET = 'build/' + UNIT + '.o'
ELF = (GAME / 'build/conker.us.elf').read_bytes()
ROM = (GAME / 'conker.us.bin').read_bytes()
SYMS = {name: r[1] for _, name, r, _ in symbol_rows(ELF) if name}


def linked(addr, size):
    at = elf_slot_offset(ELF, addr, size)
    off = addr - 0x15000000 + 0x2D4B0
    assert ELF[at:at+size] == ROM[off:off+size]
    return ROM[off:off+size]


def images(obj, model, count, sites):
    name = 'func_%08X' % model.ENTRY
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / TARGET, name)
    assert len(raw) == len(fitted) == count * 4 and refs == bindings and len(refs) == sites
    assert SYMS[name] == model.ENTRY
    assert all(model.p.SYMBOLS[n] == SYMS[n] for rows in refs.values() for _, n in rows)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = [r for r in csv.DictReader(stream) if r['function'] == name]
    changed = [i for i in range(0, len(raw), 4) if raw[i:i+4] != fitted[i:i+4]]
    assert changed == [int(r['offset'], 0) for r in guards]
    if model is actor:
        assert not changed
    else:
        assert changed == [0xD4, 0xD8, 0xDC]
        assert raw[0xD4:0xE0].hex() == '8fa300d024640010ac640004'
        assert fitted[0xD4:0xE0].hex() == '8fa700d024e40010ace40004'
    words = bound_blob(fitted, refs, SYMS)
    assert struct.pack('>%dI' % count, *words) == linked(model.ENTRY, len(raw))
    direct = bound_blob(raw, refs, SYMS)
    return [direct, words] if changed else [direct]


def exercise(model, parent, programs):
    cases = list(model.corpus())
    for words in programs:
        for c in cases:
            model.check(words, c)
    size = len(parent.BODY) * 4
    assert linked(parent.PARENT, size) == struct.pack('>%dI' % len(parent.BODY), *parent.BODY)
    seen = set()
    for i, (bits, mutation, alloc, result, submit) in enumerate(
            itertools.product(range(4), (0, 3), range(2), range(2), range(2))):
        if model is callback:
            c = model.Case(alloc=alloc, callback=result, particle=submit, mutation=mutation,
                           rng=(bits, bits & 1, bits >> 1), ghost=bool(i & 1), phase=8*(i & 1),
                           seed=bits, fcsr=bits)
        else:
            edge = (0, 55, 56, 0xFFFFFFFF)[2*alloc + result]
            c = model.Case(rng=(bits & 1, bits >> 1, edge, edge), mutation=mutation,
                           ghost_homes=bool(i & 1), phase=8*(i & 1), outcome=submit,
                           extra=edge, seed=bits, fcsr=bits)
        runs = [parent.Connected(words, c).run() for words in programs]
        for run in runs:
            parent.verify(run, c)
            seen.update(run.visits)
        if model is callback:
            a, b = runs
            assert (a.memory, a.events, a.fcsr, a.r[2]) == (b.memory, b.events, b.fcsr, b.r[2])
    assert set(range(parent.PARENT, parent.PARENT + size, 4)) <= seen
    print(hex(model.ENTRY), len(cases), 'guest cases and 64 parent cases per stream', flush=True)


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    for model, parent, native, count, sites in [
            (actor, actor_parent, actor_native, 121, 8),
            (callback, callback_parent, callback_native, 212, 19)]:
        programs = images(obj, model, count, sites)
        folder = tmp / str(model.ENTRY)
        folder.mkdir()
        (folder / 'selected-source.c').write_bytes((GAME / UNIT).read_bytes())
        with patch.object(model.p, 'O', folder), patch.object(tempfile, 'tempdir', str(folder)):
            exercise(model, parent, programs)
            native.main()
        report = json.loads((folder / 'native-qualification.json').read_text())
        assert report['executions'] == 8192 and report['effective_controls'] == 8
        assert report['source_installed']


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
