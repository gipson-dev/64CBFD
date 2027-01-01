"""Verify the ring constructor against the US ROM and Note 2678 models."""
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
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_ring_effect_150c88d0_native as native
from tools.tests import game_ring_effect_150c88d0_guest as guest
from tools.tests import game_ring_effect_150c88d0_callers as callers

GAME = ROOT / 'conker'
NAME = 'func_150C88D0'
OWNER = 'build/src/game/generated_F5800.c.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines() if f' -o {OWNER}.compact ' in line]
    obj = tmp / 'ring.o'
    subprocess.run(command[:-2] + [obj, command[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 408 and refs == bindings and len(refs) == 6
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    offsets = [int(r['offset'], 0) for r in rows]
    assert raw[0x40:0x44] == fitted[0x40:0x44] == bytes.fromhex('024e7821')
    assert offsets == [0x128, 0x12C]
    assert offsets == [i for i in range(0, 408, 4) if raw[i:i+4] != fitted[i:i+4]]
    normalized = bytearray(raw)
    for row, offset in zip(rows, offsets):
        assert struct.unpack_from('>I', raw, offset)[0] == int(row['expected'], 0)
        struct.pack_into('>I', normalized, offset, int(row['replacement'], 0))
    assert normalized == fitted
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    pos = elf_slot_offset(elf, guest.ENTRY, 408)
    streams = [list(bound_blob(normalized, refs, symbols)), list(bound_blob(fitted, bindings, symbols)),
               list(struct.unpack_from('>102I', elf, pos)), list(struct.unpack_from('>102I', rom, 0xF5D80))]
    assert all(words == streams[-1] for words in streams)
    raw_words = list(bound_blob(raw, refs, symbols))
    for case in guest.cases():
        guest.check(raw_words, case)

    # Replay both caller windows with current constants and the live descriptor.
    baseline = tmp / 'baseline/conker/build/conker.us.elf'
    baseline.parent.mkdir(parents=True)
    baseline.write_bytes(elf)
    path = GAME / command[-1]
    source = path.read_text()
    start = source.rindex('#include "structs.h"', 0, source.index('} RingDescriptor150C88D0;'))
    end = source.index('\n}', source.index('void *func_150C88D0(')) + 2
    with patch.object(native.p, 'OUT', tmp), \
            patch.object(native.p, 'installed', side_effect=lambda: path.read_text() == source), \
            patch.object(guest, 'streams', return_value=streams), \
            patch.object(native, 'selected', return_value=source[start:end]):
        guest.main()
        callers.main()
        report = native.main()
        print(len(report['effective_source_controls']), 'native controls rejected')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
