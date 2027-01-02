"""Verify the attachment trail direction store and context load under WSL."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
UNIT = 'src/game/generated_1F3780.c'
NAME = 'func_151C6A28'
ENTRY = 0x151C6A28
TARGET = 'build/' + UNIT + '.o'


def verify(raw, fitted, ledger):
    data, refs = payload(raw, NAME)
    code, linked_refs = payload(fitted, NAME)
    assert len(code) == len(data) == 840 and len(refs) == 22
    assert data[:4].hex() == '27bdfed0'
    # The owner has one float literal. The padder binds its two references.
    assert sections(raw)['.rodata'][1][:4] == struct.pack('>f', 1.1)
    for offset, kind in [(0x1d8, 'R_MIPS_HI16'), (0x1dc, 'R_MIPS_LO16')]:
        assert list(refs[offset]) == [(kind, '.rodata')]
        refs[offset] = [(kind, 'D_800AAC04')]
    assert refs == linked_refs
    with ledger.open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == NAME]
    assert [int(row['offset'], 0) for row in rows] == [0x118, 0x120]
    assert data[0x118:0x11c].hex() == '8fa6013c'
    assert data[0x120:0x124].hex() == 'e7a80114'
    swapped = bytearray(data)
    swapped[0x118:0x11c], swapped[0x120:0x124] = data[0x120:0x124], data[0x118:0x11c]
    assert swapped == code
    for row in rows:
        i = int(row['offset'], 0)
        assert int(row['expected'], 0) == int.from_bytes(data[i:i+4], 'big')
        assert int(row['replacement'], 0) == int.from_bytes(code[i:i+4], 'big')
        assert row['expected_relocations'] == row['replacement_relocations'] == '-'
        assert row['omit'] == 'false' and not row['insert_after']
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: record[1] for _, name, record, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == ENTRY and symbols['D_800AAC04'] == 0x800AAC04
    rom = (GAME / 'conker.us.bin').read_bytes()
    call = 0x1506FB60 + 0x34 - 0x15000000 + 0x2D4B0
    assert struct.unpack_from('>I', rom, call)[0] == (0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    for address, size in [(ENTRY, 840), (0x1506FB60, 136)]:
        pos = elf_slot_offset(elf, address, size)
        off = address - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+size] == rom[off:off+size]
    linked = struct.pack('>210I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, ENTRY, 840)
    assert linked == elf[pos:pos+840]
    print('210 linked words, 22 bindings, 2 scheduling guards and caller verified')
    return struct.pack('>210I', *bound_blob(data, refs, symbols)), linked


if __name__ == '__main__':
    plan = subprocess.check_output(['make', '-n', '-W', UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and f' -o {TARGET}.compact ' in line]
    assert cmd[-1] == UNIT and '-Wo,-loopunroll,0' in cmd
    with tempfile.TemporaryDirectory() as folder:
        raw = Path(folder) / 'raw.o'
        subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
        verify(raw, GAME / TARGET, GAME / 'retail_word_patches.us.csv')
