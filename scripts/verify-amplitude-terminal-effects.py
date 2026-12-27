"""Verify direct IDO output and both callback paths for func_150B89E0."""
from contextlib import ExitStack
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests import game_amplitude_terminal_150b89e0_callers as callers
from tools.tests import game_amplitude_terminal_150b89e0_factory as factory
from tools.tests import game_amplitude_terminal_150b89e0_native as native
from tools.tests import game_amplitude_terminal_150b89e0_oracle as guest

GAME = ROOT / 'conker'
screen = guest.s


def verify(tmp, source_path, manifest):
    rom_path = GAME / 'conker.us.bin'
    elf_path = GAME / 'build/conker.us.elf'
    owner = GAME / 'build/src/game/generated_E5E90.c.o'
    paths = [source_path, manifest, rom_path, elf_path, owner]
    snapshot = {path: screen.sha(path) for path in paths}

    def check_inputs():
        for path, digest in snapshot.items():
            assert screen.sha(path) == digest, path

    with manifest.open() as stream:
        assert not any(row['function'] == screen.NAME for row in csv.DictReader(stream))
    source = source_path.read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'current')

    def payload(path):
        text, symbols, refs = parse_object(path)
        sym = symbols[screen.NAME]
        i = sym['value']
        assert sym['size'] == screen.SIZE == 1380
        bindings = {k-i: v for k, v in refs.items() if i <= k < i+1380}
        assert len(bindings) == 26
        return text[i:i+1380], bindings

    code, bindings = payload(obj)
    assert (code, bindings) == payload(owner)
    rom, elf = rom_path.read_bytes(), elf_path.read_bytes()
    assert struct.unpack_from('>I', rom, 0x22E3F8)[0] == screen.ENTRY
    addresses = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = tuple(bound_blob(code, bindings, addresses))
    linked = struct.unpack_from('>345I', elf, elf_slot_offset(elf, screen.ENTRY, 1380))
    truth = struct.unpack_from('>345I', rom, screen.ROM)
    assert raw == linked == truth and raw[0] == 0x27BDFE70
    state = dict(raw_words=raw, retail_words=truth, rom=rom)

    # Use current inputs and the actual linked stream in place of the historical
    # normalized program. The raw stream has already passed full equality above.
    def linked_stream(words):
        assert tuple(words) == linked
        return linked

    with ExitStack() as stack:
        for module in (screen, factory.s):
            stack.enter_context(patch.object(module, 'FROZEN', ROOT))
            stack.enter_context(patch.object(module, 'OUT', tmp))
        stack.enter_context(patch.object(screen, 'check_inputs', check_inputs))
        stack.enter_context(patch.dict(screen.PIN, body=body(source, screen.NAME)))
        stack.enter_context(patch.object(factory.s.normalizer, 'derive', linked_stream))
        report = native.run(state)
        assert (report['cases_per_positive_run'], report['effective_negatives']) == (288, 12)
        assert guest.run(state)['cases'] == 2304
        assert callers.run(state)['cases'] == 1152
        assert callers.other_window(state)['cases'] == 96
        assert factory.run(state)['cases'] == 128
        check_inputs()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), ROOT / screen.SOURCE, GAME / 'retail_word_patches.us.csv')
