"""Verify the angle motion jump table before padding the Game object."""
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.pad_generated_object import parse_object

ENTRY = 0x1511E780
TABLE = 'jtbl_800A331C_game'


def check(path):
    text, functions, relocs = parse_object(path)
    fn, = functions.values()
    assert fn['size'] == 1232 and fn['value'] == 0 and 'func_1511E780' in functions
    assert {i: r for i, r in relocs.items() if any(s == '.rodata' for _, s in r)} == {
        364: [('R_MIPS_HI16', '.rodata')], 372: [('R_MIPS_LO16', '.rodata')]}
    assert text[366:368] == text[374:376] == bytes(2)
    parts = sections(path)
    table = parts['.rodata'][1]
    entries = parts['.rel.rodata'][1]
    assert len(entries) == 14 * 8
    with (ROOT / 'conker/conker.us.bin').open('rb') as rom:
        rom.seek(0x247DDC)
        targets = struct.unpack('>14I', rom.read(56))
    for i, (offset, info) in enumerate(struct.iter_unpack('>II', entries)):
        assert offset == 4 * i and info & 255 == 2
        index, value = struct.unpack_from('>II', parts['.symtab'][1], (info >> 8) * 16)
        assert parts['.strtab'][1][index:].split(bytes(1), 1)[0] == b'.text' and value == 0
        delta, = struct.unpack_from('>I', table, offset)
        assert delta % 4 == 0 and delta < 1232 and ENTRY + delta == targets[i]
