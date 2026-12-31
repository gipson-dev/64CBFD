"""Check the ground impact effect schedule against the US Game image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from tools.tests.test_game_ground_flash import replay
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = 'src/game/generated_176A00.c'
NAME = 'func_1514B364'
ENTRY = 0x1514B364


def schedule(code, refs):
    words = struct.unpack('>312I', code)
    order = list(range(312))
    # The actor coordinate reads stay in x, y, z, y order. The argument
    # setup and stack stores move around those reads.
    order[17:27] = [22, 23, 17, 18, 26, 19, 20, 21, 24, 25]
    # Both builds use f0 for one and f2 for zero in the flash packet.
    order[216:227] = [219, 226, 216, 217, 218, 220, 222, 221, 223, 224, 225]
    order[238:247] = [240, 241, 238, 244, 245, 246, 242, 243, 239]
    assert sorted(order) == list(range(312))
    moved = {4*i: refs[4*j] for i, j in enumerate(order) if 4*j in refs}
    return struct.pack('>312I', *(words[j] for j in order)), moved


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cc = next(shlex.split(line) for line in plan.splitlines()
              if '/cc -c ' in line and ' -o ' + obj + '.compact ' in line)
    subprocess.run(cc[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    fitted, reloc = payload(GAME / obj, NAME)
    assert len(refs) == len(reloc) == 35
    assert schedule(code, refs) == (fitted, reloc)
    differences = [i for i in range(0, len(code), 4)
                   if (code[i:i+4], refs.get(i)) != (fitted[i:i+4], reloc.get(i))]
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        offsets = [int(row['offset'], 0) for row in csv.DictReader(stream)
                   if row['function'] == NAME]
    assert len(offsets) == 29 and differences == offsets
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    linked = struct.pack('>312I', *bound_blob(fitted, reloc, symbols, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, len(code))
    assert linked == elf[at:at+len(code)] == rom[0x178814:0x178814+len(code)]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    sites = [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal]
    assert sites == [0xA3C8C, 0x1C22EC]
    for site in sites:
        call = elf_slot_offset(elf, 0x15000000 + site - 0x2D4B0, 8)
        assert elf[call:call+8] == rom[site:site+8]
    raw = struct.pack('>312I', *bound_blob(code, refs, symbols, elf_order=True))
    assert replay(raw) == replay(linked)
    print('Ground impact verified 283 direct words, 29 guards, 35 relocations and 128 paired cases.')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
