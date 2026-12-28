"""Verify the attachment burst, its parent and the composite factory."""
import csv
import json
import hashlib
from types import SimpleNamespace
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools import experiments
from tools.experiments.game_remaining_donor_candidates import function_span
from verify_ido_slots import compile_literal_slot

GAME = ROOT / 'conker'
OWNER = 'build/src/game/generated_11C2B0.c.o'
NAME = 'func_150F0A24'


def verify(tmp):
    # The historical experiment launcher only accepts its archived inputs.
    # Give the reusable models a separate context for this live build.
    base = tmp / 'baseline'
    context = SimpleNamespace(R=ROOT, C=GAME, B=base, O=tmp, FN=NAME, function_span=function_span,
                              sha=lambda path: hashlib.sha256(path.read_bytes()).hexdigest())
    with patch.object(experiments, 'game_composite_record_preset_150f0a24_match', context, create=True):
        from tools.tests import game_composite_record_preset_150f0a24_guest as guest
        from tools.tests import game_composite_record_preset_150f0a24_contracts as contracts
        from tools.tests import game_composite_record_preset_150f0a24_native as native

    raw = compile_literal_slot(tmp, OWNER, 'attachment_burst', 'D_800A1854', 14.88, guest.ENTRY, 456)
    fitted = payload(GAME / OWNER, NAME)
    assert raw == fitted and len(raw[1]) == 7
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))

    assembly = (GAME / 'asm/11C2B0.s').read_text()
    body = assembly.split('glabel ' + NAME + '\n', 1)[1].split('endlabel ' + NAME, 1)[0]
    text = (f'.set noreorder\n.set noat\n.text\n.globl {NAME}\n.type {NAME}, @function\n'
            f'{NAME}:\n{body}\n.size {NAME}, .-{NAME}\n')
    obj = tmp / 'original.o'
    subprocess.run(['mips-linux-gnu-as', '-EB', '-march=vr4300', '-mabi=32', '-o', obj, '-'],
                   input=text, text=True, check=True)
    original = payload(obj, NAME)
    assert original == raw
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}

    def linked(addr, size):
        start = addr - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, addr, size)
        assert elf[pos:pos+size] == rom[start:start+size]
        return elf[pos:pos+size]

    target = linked(guest.ENTRY, 456)
    programs = [list(struct.unpack_from('>114I', rom, 0x11DED4)), list(struct.unpack('>114I', target))]
    programs.extend(list(bound_blob(*pair, symbols)) for pair in (original, fitted, raw))
    assert all(words == programs[0] for words in programs)

    # Keep all historical replay inputs private to this invocation.
    for path in ('conker/build/conker.us.elf', 'conker/retail_layout.us.txt'):
        dest = base / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes((ROOT / path).read_bytes())
    digest = 'f2ce85ad021adccf773bc62f847b4818bca5227bfdd5d14433231f8c663fd382'
    (base / 'fingerprints.json').write_text(json.dumps({'inputs': {'conker/conker.us.bin': digest}}))
    (tmp / 'original-target.bin').write_bytes(target)
    (tmp / 'original-caller-func_150EEE00.bin').write_bytes(linked(0x150EEE00, 320))
    header = (GAME / 'include/game/attachment_position.h').read_text()
    unit = (GAME / 'src/game/attachment_burst.c').read_text()
    (tmp / 'selected-source.c').write_text(header + unit)
    with patch.object(guest, 'streams', return_value=programs):
        guest.coefficients.cache_clear()
        assert guest.coefficients()[0] == struct.unpack('>I', struct.pack('>f', 14.88))[0]
        native.main()
        contracts.main()
        guest.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
