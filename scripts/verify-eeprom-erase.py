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


def normalize(raw):
    # The queue and scratch buffer occupy opposite saved registers.
    words = list(struct.unpack('>59I', raw))
    for i in (11, 12, 28, 29):
        words[i] ^= 1 << 16
    for i in (12, 15, 29, 35, 37, 44):
        words[i] ^= 1 << 21
    # IDO saves the next block number. Retail saves the ignored return value.
    assert words[40:42] == [0x02802025, 0x02608825]
    words[40:42] = [0x00408825, words[40] ^ (1 << 21)]
    return struct.pack('>59I', *words)


def verify(tmp):
    target = GAME / OWNER
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OWNER + '.compact ' in line]
    obj = tmp / 'erase.o'
    subprocess.run(cmd[:-2] + [obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = oracle.source.payload(obj)
    fitted, bindings = oracle.source.payload(target)
    assert normalize(raw) == fitted and refs == bindings and len(refs) == 11
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == oracle.F]
    offsets = [i for i in range(0, 236, 4) if raw[i:i+4] != fitted[i:i+4]]
    assert len(rows) == 10 and [int(r['offset'], 0) for r in rows] == offsets
    for row, i in zip(rows, offsets):
        assert row['omit'] == 'false' and not row['insert_after']
        for field, code in [('expected', raw), ('replacement', fitted)]:
            assert int(row[field], 0) == int.from_bytes(code[i:i+4], 'big')
            assert row[field + '_relocations'] == (';'.join(':'.join(ref) for ref in refs.get(i, [])) or '-')

    rom = GAME / 'conker.us.bin'
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    at = elf_slot_offset(elf, oracle.ENTRY, 236)
    retail = rom.read_bytes()[oracle.ROM:oracle.ROM+236]
    assert elf[at:at+236] == retail == struct.pack('>59I', *bound_blob(fitted, refs, oracle.SYMS))
    (tmp / 'before-conker_conker.us.bin').symlink_to(rom)

    def images(label, entry=oracle.ENTRY, s=oracle.SYMS):
        # Cross-check both relocation paths on raw and normalized code.
        linked = oracle.linked(target, label + '-linked', entry, s)
        plain = oracle.linked(obj, label + '-raw', entry, s)
        assert plain == bound_blob(raw, refs, s)
        roots = [linked, bound_blob(fitted, bindings, s),
                 bound_blob(normalize(raw), refs, s),
                 list(struct.unpack('>59I', normalize(struct.pack('>59I', *plain))))]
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
