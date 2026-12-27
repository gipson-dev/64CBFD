"""Verify timed flight callback stack homes and the final FPR exchange."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.pad_generated_object import parse_object
from tools.tests import test_game_flight_callback as flight

GAME = ROOT / 'conker'
NAME = 'func_150DE7C0'
SOURCE = 'src/game/generated_10B7D0.c'


def payload(path):
    text, symbols, refs = parse_object(path)
    start = symbols[NAME]['value']
    assert symbols[NAME]['size'] == 780
    return text[start:start+780], {i-start: v for i, v in refs.items() if start <= i < start+780}


def verify(tmp, source, manifest):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    obj, _ = compile_owner(ROOT, tmp, source.read_text(), 'flight')
    asm, padded = tmp / 'flight.s', tmp / 'padded.o'
    subprocess.run([sys.executable, '../tools/pad_generated_object.py', obj, 'asm/10B7D0.s',
                    asm, '--word-patches', manifest, '--filename', 'generated_10B7D0'],
                   cwd=GAME, check=True)
    subprocess.run(['mips-linux-gnu-as', '-EB', '-mtune=vr4300', '-march=vr4300', '-mabi=32',
                    '-I', 'include', '-o', padded, asm], cwd=GAME, check=True)
    assert padded.read_bytes() == (GAME / 'build' / (SOURCE + '.o')).read_bytes()
    raw, refs = payload(obj)
    fitted, final_refs = payload(padded)
    assert refs == final_refs and len(refs) == 24
    with manifest.open() as stream:
        offsets = [int(row['offset'], 16)//4 for row in csv.DictReader(stream)
                   if row['function'] == NAME]
    assert offsets == [123, 125, 128, 129, 164, 165, 166]
    # Only the f2/f12 field may change. MTC1 encodes it at bit 11.
    words = struct.unpack('>195I', raw)
    for i, (before, after) in enumerate(zip(words, struct.unpack('>195I', fitted))):
        if i in offsets:
            shift = 11 if i == 123 else 16
            assert {before >> shift & 31, after >> shift & 31} == {2, 12}
            assert before ^ after == (2 ^ 12) << shift
        else:
            assert before == after
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    linked = struct.unpack_from('>195I', elf, elf_slot_offset(elf, flight.ENTRY, 780))
    truth = struct.unpack_from('>195I', rom, 0x10BC70)
    assert tuple(bound_blob(fitted, refs, symbols)) == truth == linked
    flight.FlightTests.setUpClass()
    case = flight.FlightTests()
    case.test_guest()
    # Include the inherited stack bytes when both sampled endpoints coincide.
    for program in (bound_blob(raw, refs, symbols), linked):
        assert flight.replay(program, rom) == (case.seen, case.records)
    case.test_native()
    print('195 words, 24 relocations, 128 guest cases and native profiles passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / SOURCE, GAME / 'retail_word_patches.us.csv')
