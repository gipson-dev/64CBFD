"""Verify motion jump tables before padding the Game object."""
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.pad_generated_object import parse_object

ENTRY = 0x1511E780
TABLE = 'jtbl_800A331C_game'


SLIDE_TABLE = 'jtbl_800A3198_game'


def check(path):
    check_table(path, ENTRY, 1232, 364, 372, 0x247DDC, 14)


def check_sliding(path):
    check_table(path, 0x1511B07C, 1184, 300, 308, 0x247C58, 8)


def check_table(path, entry, size, hi, lo, rom_offset, count):
    text, functions, relocs = parse_object(path)
    fn, = functions.values()
    assert fn['size'] == size and fn['value'] == 0 and f'func_{entry:08X}' in functions
    assert {i: r for i, r in relocs.items() if any(s == '.rodata' for _, s in r)} == {
        hi: [('R_MIPS_HI16', '.rodata')], lo: [('R_MIPS_LO16', '.rodata')]}
    assert text[hi+2:hi+4] == text[lo+2:lo+4] == bytes(2)
    parts = sections(path)
    table = parts['.rodata'][1]
    entries = parts['.rel.rodata'][1]
    assert len(entries) == count * 8
    with (ROOT / 'conker/conker.us.bin').open('rb') as rom:
        rom.seek(rom_offset)
        targets = struct.unpack(f'>{count}I', rom.read(count * 4))
    for i, (offset, info) in enumerate(struct.iter_unpack('>II', entries)):
        assert offset == 4 * i and info & 255 == 2
        index, value = struct.unpack_from('>II', parts['.symtab'][1], (info >> 8) * 16)
        assert parts['.strtab'][1][index:].split(bytes(1), 1)[0] == b'.text' and value == 0
        delta, = struct.unpack_from('>I', table, offset)
        assert delta % 4 == 0 and delta < size and entry + delta == targets[i]
