"""Check the raw actor sound dispatcher, linked callers and guest behavior."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from tools.tests import game_object_audio_10010ffc_oracle as oracle
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_10010FFC'
UNIT = 'src/init_EB00.c'
ENTRY = 0x10010FFC
CALLS = [0x61180, 0x1054AC, 0x1D702C, 0x1D7134, 0x1D7240,
         0x1D7354, 0x1D7448, 0x1D874C, 0x1DBC44]


def check_image(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cc = next(shlex.split(line) for line in plan.splitlines()
              if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cc[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    assert len(code) == 460 and len(refs) == 6
    assert code[:4] == bytes.fromhex('27bdffc0')
    assert (code, refs) == payload(GAME / obj, NAME)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    words = list(bound_blob(code, refs, symbols))
    start = elf_slot_offset(elf, ENTRY, len(code))
    assert struct.pack('>115I', *words) == elf[start:start+460] == rom[0x10FFC:0x111C8]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    assert [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal] == CALLS
    for offset in CALLS:
        at = elf_slot_offset(elf, 0x15000000 + offset - 0x2D4B0, 4)
        assert elf[at:at+4] == jal
    return words


def main():
    with tempfile.TemporaryDirectory() as tmp:
        words = check_image(Path(tmp))
    seen = set()
    cases = oracle.cases()
    for case in cases:
        machine = oracle.Oracle(words, oracle.fixture(case), case)
        machine.run()
        oracle.check(machine, case)
        seen.update(machine.visits)
    covered = len(seen.intersection(range(ENTRY, ENTRY + 460, 4)))
    assert len(cases) >= 776 and covered >= 109
    print(f'{NAME} matched 115 words, 6 relocations and 9 calls. '
          f'{len(cases)} guest cases covered {covered} words.')


if __name__ == '__main__':
    main()
