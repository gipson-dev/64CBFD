"""Replay the live ring updater without the historical 21-word projection."""
import csv
import json
import shlex
import struct
import subprocess
import tempfile
from contextlib import ExitStack
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_ring_motion_update_1515c388_reference as guest
from tools.tests import game_ring_motion_update_1515c388_callers as callers
from tools.tests import game_ring_motion_update_1515c388_native as native

NAME = 'func_1515C388'
SOURCE = GAME / 'src/game_1897A0.c'
LEDGER = GAME / 'retail_word_patches.us.csv'
TARGET = 'build/src/game_1897A0.c.o'


def verify(tmp, source, ledger):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and f' -o {TARGET}.compact ' in line]
    obj = tmp / 'owner.o'
    snapshot = source.read_bytes()
    subprocess.run(cmd[:-2] + [obj, source.relative_to(GAME)], cwd=GAME, check=True)
    raw = payload(obj, NAME)
    fitted = payload(GAME / TARGET, NAME)
    assert raw == fitted and len(raw[0]) == 428 and len(raw[1]) == 4
    with ledger.open() as stream:
        assert all(row['function'] != NAME for row in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    syms = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert syms[NAME] == guest.ENTRY

    def linked(addr, size, offset=None):
        pos = elf_slot_offset(elf, addr, size)
        off = addr - 0x15000000 + 0x2D4B0 if offset is None else offset
        data = rom[off:off+size]
        assert len(data) == size and elf[pos:pos+size] == data
        return data

    truth = struct.unpack('>107I', linked(guest.ENTRY, 428))
    images = [list(truth), list(bound_blob(*raw, syms)), list(bound_blob(*fitted, syms))]
    assert images[0] == images[1] == images[2]
    table = linked(callers.TABLE, 64, 0x22ECC0)
    assert struct.unpack_from('>I', table, 32)[0] == guest.ENTRY
    (tmp / 'outer-table-original.bin').write_bytes(table)
    for addr, size in ((callers.PARENT, 400), (guest.APPEND, 160), (guest.REMOVE, 88)):
        (tmp / f'func_{addr:08X}-original.bin').write_bytes(linked(addr, size))
    (tmp / 'baseline').mkdir()
    (tmp / 'baseline/conker').symlink_to(GAME, target_is_directory=True)
    (tmp / 'selected-source.c').write_bytes(snapshot)

    # The archived packet pins an older source and guard list. Bind the
    # same execution oracles to the freshly verified streams and live C.
    def check_snapshot():
        assert source.read_bytes() == snapshot == (tmp / 'selected-source.c').read_bytes()
        return source == SOURCE

    with ExitStack() as ctx:
        for module in (guest, callers, native, guest.fp32):
            ctx.enter_context(patch.object(module, 'O', tmp))
        for module in (guest, callers):
            ctx.enter_context(patch.object(module, 'streams', return_value=images))
        for method in ('prepare', 'installed'):
            ctx.enter_context(patch.object(guest.target_packet, method, check_snapshot))
        guest.main()
        report = json.loads((tmp / 'guest.json').read_text())
        assert report['cases'] == 7495 and report['access_cut_triples'] == 176
        parent = callers.main()
        assert parent['cases'] == 1024 and len(parent['effective_controls']) == 3
        result = native.main()
        assert result['executions'] == 4008 and len(result['effective_controls']) == 4
        check_snapshot()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder), SOURCE, LEDGER)
