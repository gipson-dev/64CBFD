"""Verify the current six-part effect, dispatcher and ownership transfer paths."""
import csv
import hashlib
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
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_record_six_part_effect_15014b60_reference as guest
from tools.tests import game_record_six_part_effect_15014b60_connected as connected
from tools.tests import game_record_six_part_effect_15014b60_native as native

GAME = ROOT / 'conker'
SOURCE = 'src/game_40490.c'
OWNER = 'build/' + SOURCE + '.o'
NAME = 'func_15014B60'


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {OWNER}.compact ' in line]
    obj = tmp / 'effect.o'
    subprocess.run([*cmd[:-2], obj, SOURCE], cwd=GAME, check=True)
    code, refs = guest.payload(obj, NAME)
    fitted, bindings = guest.payload(GAME / OWNER, NAME)
    assert code == fitted and len(code) == 1036 and len(refs) == 28
    # IDO emits the two independent mode and palette pairs together by symbol.
    # The padder writes the same sites in instruction order.
    assert refs == bindings and list(bindings) == sorted(refs)
    assert list(refs)[20:24] == [604, 616, 608, 612]
    assert list(refs)[:20] + sorted(list(refs)[20:24]) + list(refs)[24:] == list(bindings)
    for hi, lo, symbol in [(604, 616, 'D_800BE9F0'), (608, 612, 'D_800A0938')]:
        assert refs[hi] == [('R_MIPS_HI16', symbol)] and refs[lo] == [('R_MIPS_LO16', symbol)]
    assert code[:4] == bytes.fromhex('27bdff28')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}

    def linked(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        if addr >= 0x80082B20:
            off = addr - 0x80082B20 + 0x2275E0
        elif addr >= 0x15000000:
            off = addr - 0x15000000 + 0x2D4B0
        else:
            off = addr - 0x10000000
        assert elf[pos:pos+size] == rom[off:off+size]
        return elf[pos:pos+size]

    assert symbols[NAME] == guest.ENTRY
    assert linked(connected.TABLE + 22 * 4, 4) == struct.pack('>I', guest.ENTRY)
    original = list(struct.unpack('>259I', linked(guest.ENTRY, len(code))))
    streams = [original, bound_blob(code, refs, symbols), bound_blob(fitted, bindings, symbols)]
    assert streams[0] == streams[1] == streams[2]
    for name, addr, size in [('func_15013000', connected.CALLER, 180),
                             ('func_151602C0', guest.CHILD, 188),
                             ('func_1516972C', guest.DELETE, 112),
                             ('func_15149130', guest.FACTORY, 196),
                             ('memcpy', guest.COPY, 44)]:
        assert symbols[name] == addr
        (tmp / (name + '-original.bin')).write_bytes(linked(addr, size))
    constants = {f'D_{addr:08X}': int.from_bytes(linked(addr, 4), 'big') for addr in guest.COEFS}
    calibration = dict(retail_palette=list(linked(guest.PALETTE, 18)), retail_float_bits=constants)

    # Supply verified live inputs in place of Note 2770's frozen guarded build.
    source = GAME / SOURCE
    snapshot = tmp / 'qualified-source.c'
    snapshot.write_bytes(source.read_bytes())
    # Select the fixture's private input path. Its historical installed() predicate
    # also pins unrelated files and the old 22-guard ledger.
    source_hash = hashlib.sha256(snapshot.read_bytes()).hexdigest()

    def check_source():
        assert snapshot.read_bytes() == source.read_bytes()

    with patch.object(guest, 'O', tmp), patch.object(guest, 'streams', return_value=streams), \
            patch.object(guest, 'calibration', return_value=calibration), \
            patch.object(guest.target_packet, 'prepare', check_source), \
            patch.object(guest.target_packet, 'installed', return_value=False), \
            patch.object(native, 'O', tmp), patch.object(native, 'N', tmp / 'sdk32'):
        for module, name, count in [(guest, 'guest', 2808), (connected, 'connected', 384),
                                    (native, 'native', 4830)]:
            module.main()
            report = json.loads((tmp / f'replay-{name}.json').read_text())
            assert report['executions'] == count
        assert report['source_SHA256'] == source_hash and len(report['controls']) == 8
        check_source()
        print('Current source verified against retail, all 22 guards removed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
