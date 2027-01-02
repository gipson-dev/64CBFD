"""Verify the US EEPROM slot eraser without accessing save files."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_save_slot_erase_oracle as oracle
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
OWNER = 'build/src/game_33990.c.o'


def verify(tmp):
    target = GAME / OWNER
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OWNER + '.compact ' in line]
    obj = tmp / 'erase.o'
    subprocess.run(cmd[:-2] + [obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = oracle.source.payload(obj)
    fitted, bindings = oracle.source.payload(target)
    assert raw == fitted and refs == bindings and len(refs) == 11
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == oracle.F]
    assert not rows
    # Preserve the first result before setting up the second queue argument.
    assert struct.unpack_from('>2I', raw, 160) == (0x00408825, 0x02A02025)

    rom = GAME / 'conker.us.bin'
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    at = elf_slot_offset(elf, oracle.ENTRY, 236)
    retail = rom.read_bytes()[oracle.ROM:oracle.ROM+236]
    assert elf[at:at+236] == retail == struct.pack('>59I', *bound_blob(fitted, refs, oracle.SYMS))
    (tmp / 'before-conker_conker.us.bin').symlink_to(rom)

    def images(label, entry=oracle.ENTRY, s=oracle.SYMS):
        # Cross-check both relocation paths on raw and fitted code.
        linked = oracle.linked(target, label + '-linked', entry, s)
        plain = oracle.linked(obj, label + '-raw', entry, s)
        assert plain == bound_blob(raw, refs, s)
        roots = [linked, bound_blob(fitted, bindings, s),
                 bound_blob(raw, refs, s), plain]
        assert all(words == linked for words in roots)
        return roots, plain

    with patch.object(oracle, 'o', tmp), patch.object(oracle, 'images', images):
        print(json.dumps(oracle.guest_suite()), flush=True)
        print(json.dumps(oracle.caller_suite()), flush=True)
        text = (GAME / cmd[-1]).read_text()
        start = text.index('/* Erase both EEPROM blocks')
        body = text[start:text.index('\n}', start)+2]
        print(json.dumps(oracle.native_suite(body)), flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
