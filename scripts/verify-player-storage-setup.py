"""Check the player storage allocation schedule against the US Game image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = 'src/game_32740.c'
NAME = 'func_15005290'
ENTRY = 0x15005290


def schedule(code, refs):
    words = list(struct.unpack('>141I', code))
    # The buffer table lives across the second allocation. Both s0 and s2
    # are saved registers, redefined before the record loop uses them.
    assert words[63:72] == [
        0x3C100000, 0x26100000, 0xAE020000, 0x02202025, 0x24050001,
        0x24060001, 0x0C000000, 0x00003825, 0xAE020004,
    ]
    assert words[74] == 0x3C120000
    for index, fields in [(63, (16,)), (64, (21, 16)), (65, (21,)), (71, (21,))]:
        for shift in fields:
            words[index] += (18 - 16) << shift

    # Materialize all three pointers and the signed resource key before
    # setting the index and byte offset to zero.
    assert words[77:83] == [
        0x00008025, 0x00008825, 0x26D60000, 0x26730000, 0x26520000, 0x0320A825,
    ]
    order = list(range(141))
    order[77:83] = [79, 80, 81, 82, 77, 78]
    moved = {4*i: refs[4*j] for i, j in enumerate(order) if 4*j in refs}
    assert words[91] == 0x0111A021
    words[91] = 0x0228A021  # record base + byte offset, operands exchanged
    return struct.pack('>141I', *(words[j] for j in order)), moved


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cc = next(shlex.split(line) for line in plan.splitlines()
              if '/cc -c ' in line and ' -o ' + obj + '.compact ' in line)
    subprocess.run(cc[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    fitted, reloc = payload(GAME / obj, NAME)
    assert len(refs) == len(reloc) == 32
    assert schedule(code, refs) == (fitted, reloc)
    differences = [i for i in range(0, len(code), 4)
                   if (code[i:i+4], refs.get(i)) != (fitted[i:i+4], reloc.get(i))]
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        offsets = [int(row['offset'], 0) for row in csv.DictReader(stream)
                   if row['function'] == NAME]
    assert len(offsets) == 11 and differences == offsets
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    linked = struct.pack('>141I', *bound_blob(fitted, reloc, symbols, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, len(code))
    assert linked == elf[at:at+len(code)] == rom[0x32740:0x32740+len(code)]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    assert [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal] == [0x35390]
    call = elf_slot_offset(elf, 0x15007EE0, 8)
    assert elf[call:call+8] == rom[0x35390:0x35398]
    print('Player storage verified 130 direct words, 11 guards, 32 relocations and one caller.')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
