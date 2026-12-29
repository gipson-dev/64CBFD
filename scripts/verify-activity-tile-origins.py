"""Replay the activity-driven tile origins with the live IDO object and SDK32 source."""
import csv
import json
import os
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob

SOURCE = 'src/game/generated_10CD70.c'
NAME = 'func_150DF920'


def verify_schedule(raw, refs, fitted, bindings):
    """Derive every allowed difference independently of the CSV."""
    words = list(struct.unpack('>172I', raw))
    # IDO reserves 72 bytes. Retail reserves 112 and places the command
    # pointer and fade cursor in different private spill slots.
    for i, old, new in [(0, -72, -112), (171, 72, 112), (70, 64, 72),
                        (73, 64, 72), (72, 60, 56), (75, 60, 56)]:
        assert words[i] & 0xffff == old & 0xffff
        words[i] = (words[i] & 0xffff0000) | (new & 0xffff)
    words[60], words[61] = words[61], words[60]
    moved = refs.copy()
    moved[240], moved[244] = moved[244], moved[240]
    assert moved == bindings

    # Signed command equality tests accept exchanged register operands.
    for i in (94, 96, 102, 104, 106):
        word = words[i]
        assert word >> 26 in (4, 5, 20, 21)
        words[i] = (word & ~0x03ff0000) | ((word >> 16 & 31) << 21) | ((word >> 21 & 31) << 16)

    # Only the masked lower coordinate and the final packed command use
    # different temporary registers. Preserve the opcode and all other bits.
    for i, fields in {
        138: [(16, 24, 3)], 146: [(21, 24, 3)],
        148: [(16, 25, 24)], 151: [(16, 25, 24)],
        152: [(16, 25, 24), (11, 8, 25)],
        154: [(21, 8, 25), (11, 9, 8)], 155: [(16, 10, 9)],
        156: [(21, 9, 8), (16, 10, 9), (11, 11, 10)], 157: [(16, 11, 10)],
    }.items():
        for shift, old, new in fields:
            assert (words[i] >> shift) & 31 == old
            words[i] = (words[i] & ~(31 << shift)) | (new << shift)
    assert struct.pack('>172I', *words) == fitted


def verify(tmp):
    # The historical fixtures look up symbols in a baseline directory.
    # Point that directory at the live build and keep all replay output temporary.
    manifest = GAME.parent / 'tools/experiments/game_activity_tile_origin_150df920_manifest.json'
    base = tmp / json.loads(manifest.read_text())['build'] / 'baseline'
    base.mkdir(parents=True)
    (base / 'conker').symlink_to(GAME, target_is_directory=True)
    with patch.dict(os.environ, CBFD_CONSUMER_ROOT=str(tmp), CBFD_ACTIVITY_TILE_150DF920_OUT=str(tmp)):
        from tools.experiments import game_activity_tile_origin_150df920_match as target
        from tools.tests import game_activity_tile_origin_150df920_models as guest
        from tools.tests import game_activity_tile_origin_150df920_caller as caller
        from tools.tests import game_activity_tile_origin_150df920_native as native
        from tools.tests import game_activity_tile_origin_150df920_faults as faults

    obj = 'build/' + SOURCE + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and f' -o {obj}.compact ' in line]
    compact = tmp / 'owner.o'
    subprocess.run([*cmd[:-2], compact, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(compact, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(raw) == len(fitted) == 688
    verify_schedule(raw, refs, fitted, bindings)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == NAME]
    offsets = [i for i in range(0, 688, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    # Frame and spill locations, independent address setup, signed opcode
    # comparisons and the final tile packing temporaries are still guarded.
    guarded_words = [0, 60, 61, 70, 72, 73, 75, 94, 96, 102, 104, 106,
                     138, 146, 148, 151, 152, 154, 155, 156, 157, 171]
    assert offsets == [4 * word for word in guarded_words]
    assert offsets == [int(row['offset'], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert not row['insert_after'] and row['omit'] == 'false'
        for key, code, sites in [('expected', raw, refs), ('replacement', fitted, bindings)]:
            assert int(row[key], 0) == struct.unpack_from('>I', code, i)[0]
            labels = '|'.join(f'{kind}:{name}' for kind, name in sites.get(i, []))
            assert row[key + '_relocations'] == (labels or '-')

    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    for label, address, pos, size in [('target', target.ENTRY, 0x10CDD0, 688),
                                      ('caller', caller.CALLER, 0x1A1EA8, 172),
                                      ('table', caller.TABLE, 0x2317C4, 112)]:
        at = elf_slot_offset(elf, address, size)
        assert elf[at:at+size] == rom[pos:pos+size]
        (tmp / f'original-{label}.bin').write_bytes(rom[pos:pos+size])
    streams = (struct.unpack('>172I', (tmp / 'original-target.bin').read_bytes()),
               tuple(bound_blob(raw, refs, target.SYMBOLS)),
               tuple(bound_blob(fitted, bindings, target.SYMBOLS)))
    assert streams[0] == streams[2]
    with patch.object(guest, 'streams', return_value=streams):
        guest.main()
        caller.main()
        faults.main()

    source = (GAME / SOURCE).read_text()
    start = source.index('#include "structs.h"')
    end = source.index('\n}', source.index('void ' + NAME + '(')) + 2
    with patch.object(native, 'BODY', source[start:end]), patch.object(target, 'R', GAME.parent):
        native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
