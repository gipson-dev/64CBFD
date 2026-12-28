"""Verify timed flight callback stack homes and direct literal loads."""
import csv
import runpy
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
    pool = 'D_800A0D58'
    named = tmp / 'generated_10B7D0.o'
    named.write_bytes(obj.read_bytes())
    runpy.run_path(str(ROOT / 'scripts/verify-game-effect-pools.py'))['check_pool'](named, pool)
    asm, padded = tmp / 'flight.s', tmp / 'padded.o'
    subprocess.run([sys.executable, '../tools/pad_generated_object.py', obj, 'asm/10B7D0.s',
                    asm, '--word-patches', manifest, '--rodata-symbol', pool, '--filename', 'generated_10B7D0'],
                   cwd=GAME, check=True)
    subprocess.run(['mips-linux-gnu-as', '-EB', '-mtune=vr4300', '-march=vr4300', '-mabi=32',
                    '-I', 'include', '-o', padded, asm], cwd=GAME, check=True)
    assert padded.read_bytes() == (GAME / 'build' / (SOURCE + '.o')).read_bytes()
    raw, refs = payload(obj)
    fitted, final_refs = payload(padded)
    assert raw == fitted and len(refs) == 24
    assert {i for i, rows in refs.items() if any(n == '.rodata' for _, n in rows)} == {256, 260, 496, 500}
    assert final_refs == {i: [(kind, pool if n == '.rodata' else n) for kind, n in rows]
                          for i, rows in refs.items()}
    with manifest.open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    assert symbols[pool] == 0x800A0D58 and symbols['D_800A0D5C'] == 0x800A0D5C
    pos = elf_slot_offset(elf, symbols[pool], 8)
    assert elf[pos:pos+8] == rom[0x245818:0x245820] == bytes.fromhex('3e3851ec 44308000')
    symbols['.rodata'] = symbols[pool]
    linked = struct.unpack_from('>195I', elf, elf_slot_offset(elf, flight.ENTRY, 780))
    truth = struct.unpack_from('>195I', rom, 0x10BC70)
    assert tuple(bound_blob(fitted, final_refs, symbols)) == truth == linked
    assert tuple(bound_blob(raw, refs, symbols)) == truth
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
