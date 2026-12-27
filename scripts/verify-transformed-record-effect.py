"""Verify the transformed effect directly against the US ROM and packet model."""
from contextlib import ExitStack
import csv
import json
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_record_transformed_effect_150144b8_native as native
from tools.tests import game_record_transformed_effect_150144b8_reference as guest

GAME = ROOT / 'conker'
NAME = 'func_150144B8'
SOURCE = GAME / 'src/game_40490.c'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    owner = GAME / 'build/src/game_40490.c.o'
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    obj, _ = compile_owner(ROOT, tmp, source.read_text(), 'current')
    code, refs = guest.payload(obj, NAME)
    assert len(code) == 660 and len(refs) == 13
    assert (code, refs) == guest.payload(owner, NAME)
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = list(guest.bound_blob(code, refs, symbols))
    linked = list(struct.unpack_from('>165I', elf, elf_slot_offset(elf, guest.ENTRY, 660)))
    assert raw == linked == list(struct.unpack_from('>165I', rom, 0x41968))
    constants = {}
    for name in ('D_80096688', 'D_8009668C'):
        address = symbols[name]
        off = 0x2275E0 + address - 0x80082B20
        value = struct.unpack_from('>I', rom, off)[0]
        assert value == struct.unpack_from('>I', elf, elf_slot_offset(elf, address, 4))[0]
        constants[name] = value
    (tmp / 'bindings.json').write_text(json.dumps(dict(retail_float_bits=constants)))

    # Keep the original adoption packet immutable. Use this run's source, guards
    # and object fingerprints for the native replay and its dispatcher.
    packet = native.target_packet
    pins = {p: packet.sha(p) for p in (source, manifest, owner)}

    def check_inputs():
        for path, digest in pins.items():
            assert packet.sha(path) == digest, path

    with ExitStack() as stack:
        stack.enter_context(patch.object(guest, 'O', tmp))
        stack.enter_context(patch.object(native, 'O', tmp))
        stack.enter_context(patch.object(native, 'N', tmp / 'native'))
        stack.enter_context(patch.object(packet, 'prepare', check_inputs))
        stack.enter_context(patch.object(packet, 'installed', lambda: source == SOURCE))
        if source != SOURCE:
            (tmp / 'qualified-source.c').write_bytes(source.read_bytes())
        native.main()
        report = json.loads((tmp / 'replay-native.json').read_text())
        assert report['source_SHA256'] == pins[source]
        assert report['executions'] == 12150 and len(report['controls']) == 6
        count = 0
        for case in guest.cases():
            model = guest.Semantics(case)
            try:
                model.run()
                expected = None
            except guest.MemoryBoundary as failure:
                expected = failure.args
            for words in (raw, linked):
                machine = guest.Oracle(words, case)
                error = guest.finish(machine)
                assert (guest.public(machine.memory), machine.calls, machine.observed, error) == (
                    guest.public(model.m), model.calls, model.observed, expected), case
                if error is None:
                    assert machine.r[2] == 1
            count += 1
        assert count == 2258
        check_inputs()
        print('165 direct words, 13 relocation sites and 2258 cases per guest stream passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), SOURCE, GAME / 'retail_word_patches.us.csv')
