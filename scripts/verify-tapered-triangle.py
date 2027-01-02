"""Verify the tapered triangle renderer against the cartridge and SDK32 C."""
import csv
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
from tools.tests import game_tapered_triangle_renderer_151564f8_guest as guest
from tools.tests import game_tapered_triangle_renderer_151564f8_native as native

UNIT = 'src/game/generated_183640.c'
TARGET = 'build/' + UNIT + '.o'
ELF = (GAME / 'build/conker.us.elf').read_bytes()
ROM = (GAME / 'conker.us.bin').read_bytes()
SYMS = {name: r[1] for _, name, r, _ in symbol_rows(ELF) if name}


def linked(addr, size):
    at = elf_slot_offset(ELF, addr, size)
    off = addr - 0x15000000 + 0x2D4B0
    assert ELF[at:at+size] == ROM[off:off+size]
    return ROM[off:off+size]


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj.relative_to(GAME), UNIT], cwd=GAME, check=True)
    name = 'func_151564F8'
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / TARGET, name)
    assert len(raw) == len(fitted) == 1024 and refs == bindings and len(refs) == 12
    assert SYMS[name] == guest.ENTRY
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = [r for r in csv.DictReader(stream) if r['function'] == name]
    differences = {i for i in range(0, 1024, 4) if raw[i:i+4] != fitted[i:i+4]}
    assert len(guards) == len(differences) == 15
    assert min(differences) == 0xC0 and max(differences) == 0x140
    assert differences == {int(row['offset'], 16) for row in guards}
    for row in guards:
        i = int(row['offset'], 16)
        assert int(row['expected'], 16) == struct.unpack_from('>I', raw, i)[0]
        assert int(row['replacement'], 16) == struct.unpack_from('>I', fitted, i)[0]
        assert row['expected_relocations'] == row['replacement_relocations'] == '-'
    for addr, size in [(guest.ENTRY, 1024), (0x151D5D60, 208)]:
        (tmp / f'original-func_{addr:08X}.bin').write_bytes(linked(addr, size))
    with patch.object(guest.r, 'O', tmp):
        assert tuple(bound_blob(fitted, refs, SYMS)) == guest.truth()
        images = [('retail', guest.truth()), ('raw', tuple(bound_blob(raw, refs, SYMS)))]
        cases = list(guest.corpus())
        assert len(cases) == 1568
        for case in cases:
            guest.compare(case, images)
        for view, fresh, page, mask in itertools.product((0, 3), range(2), range(2), (0, 4, 8, 16, 32)):
            guest.compare(guest.Case(view=view, fresh=fresh, page=page, mutation=mask, seed=17),
                          images, True)
        for buffer, phase in itertools.product((guest.OUTPUT, guest.OWNER + 16), (0, 8)):
            guest.compare(guest.Case(buffer=buffer, fresh=0, phase=phase), images)
        assert guest.caller_screen(images) == 16
        print('1568 guest, 40 connected, four alias and 16 dispatcher cases passed', flush=True)
        # Feed the current translation unit to the historical replay harness.
        # Its original packet pins an obsolete owner and 108 guards.
        (tmp / 'selected-source.c').write_bytes((GAME / UNIT).read_bytes())
        with patch.object(native.target_packet, 'prepare', return_value=None), \
                patch.object(native.target_packet, 'installed', return_value=False):
            report = native.main()
            assert report['executions'] == 4704 and report['effective_source_controls'] == 10


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
