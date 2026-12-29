"""Check the direct random-angle loop, its providers and both caller windows."""
import csv
import json
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_random_angle_dispatch_1514c858_match_guest as guest
from tools.tests import game_random_angle_dispatch_1514c858_match_caller as caller
from tools.tests import game_random_angle_dispatch_1514c858_match_native as native

C = ROOT / 'conker'
SOURCE = C / guest.SOURCE
LEDGER = C / 'retail_word_patches.us.csv'
FIXTURES = C / 'build/game-next-function-1514c858-n289-private'


def check(tmp):
    with LEDGER.open() as fp:
        assert all(row['function'] != guest.FN for row in csv.DictReader(fp))
    raw, _ = compile_owner(ROOT, tmp, SOURCE.read_text(), guest.FN)
    elf = (C / 'build/conker.us.elf').read_bytes()
    rom = (C / 'conker.us.bin').read_bytes()

    def retail(address, size):
        offset = address - 0x15000000 + 0x2D4B0
        start = guest.elf_slot_offset(elf, address, size)
        original = rom[offset:offset+size]
        assert len(original) == size and elf[start:start+size] == original
        return original

    symbols = {name: row[1] for _, name, row, _ in guest.symbol_rows(elf) if name}
    natural = tuple(guest.bound_blob(*guest.payload(raw, guest.FN), symbols))
    original = struct.unpack('>135I', retail(guest.ENTRY, 540))
    fitted = C / 'build/src/game/generated_176A00.c.o'
    linked = tuple(guest.bound_blob(*guest.payload(fitted, guest.FN), symbols))
    assert natural == original == linked
    pos = guest.elf_slot_offset(elf, guest.LUT, 260)
    assert struct.unpack_from('>65I', elf, pos) == guest.SINE_BITS
    interfaces = tmp / 'interfaces-v3'
    interfaces.mkdir()
    sizes = {pc: spec[0] for pc, spec in caller.WINDOWS.items()}
    sizes.update({guest.SINE: 27, guest.RNG: 18})
    for pc, words in sizes.items():
        (interfaces / f'func_{pc:08X}.bin').write_bytes(retail(pc, words*4))
    for name in ['abi-v6.json', 'abi-v16.json']:
        (tmp / name).write_bytes((FIXTURES / name).read_bytes())
    (tmp / 'selected-source-v15.c').write_bytes(SOURCE.read_bytes())
    guest.O = caller.O = native.O = tmp
    guest.streams = caller.streams = lambda: (original, natural, linked)
    guest.main()
    caller.main()
    native.main()
    for name in ['guest-v18.json', 'caller-v21.json', 'native-v20.json']:
        assert json.loads((tmp / name).read_bytes())['passed']


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=C / 'build') as folder:
        check(Path(folder))
