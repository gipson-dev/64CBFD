"""Check extended owner packet scheduling using the Note 2932 model and frozen baseline."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from verify_ido_slots import compile_literal_slot
from tools.tests import game_owner_packet_1514eecc_match_native as native
from tools.tests import game_owner_packet_1514eecc_match_guest as guest

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_179F30.c')
NAME = 'func_1514EECC'


def verify(tmp):
    raw, refs = compile_literal_slot(tmp, 'build/src/game/generated_179F30.c.o',
                                     'extended_owner_packet', 'D_800A5E48', 0.15, guest.ENTRY, 580)
    target, bindings = payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    assert (raw, refs) == (target, bindings) and len(refs) == 17
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))

    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}

    def retail(address, count):
        size = count * 4
        offset = address - 0x15000000 + 0x2D4B0 if address >= 0x15000000 else address - 0x10000000
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return struct.unpack_from(f'>{count}I', rom, offset)

    # Check the literal and the indirect caller in the linked image and US ROM.
    for address, value in [(0x800A5E48, 0x3E19999A), (0x8008AA70 + 28*4, guest.ENTRY)]:
        pos = elf_slot_offset(elf, address, 4)
        offset = address - 0x80082B20 + 0x2275E0
        assert elf[pos:pos+4] == rom[offset:offset+4] == struct.pack('>I', value)

    original = retail(guest.ENTRY, 145)
    assert tuple(bound_blob(target, bindings, symbols)) == original
    candidate = tuple(bound_blob(raw, refs, symbols))
    providers = {}
    for addr, size in [(guest.ALLOC, 41), (guest.FACTORY, 53), (guest.FORWARD, 28), (guest.COPY, 11)]:
        providers.update(zip(range(addr, addr+4*size, 4), retail(addr, size)))
    seen = set()
    with patch.object(guest, 'connected', return_value=providers), patch.object(guest, 'SYMBOLS', symbols):
        for count, case in enumerate(guest.corpus(), 1):
            for code in (original, candidate):
                machine = guest.Machine(code, case)
                machine.run().verify(guest.reference(machine.initial, case))
                seen.update(machine.visits)
    assert count == 658 and set(range(guest.ENTRY, guest.ENTRY+580, 4)) <= seen
    print(count, 'cases per stream, 145 words visited, 17 bindings, zero guards')

    # Supply the live split sources in the layout expected by the Note 2932 harness.
    owner = (GAME / OWNER).read_text()
    common = owner[owner.index('typedef struct { f32 v[6];'):owner.index('extern f32 D_800A5E08')]
    header = (GAME / 'include/game/owner_packet.h').read_text()
    packet = header[header.index('typedef struct {\n'):header.index('#endif')]
    pos = common.index('typedef struct { PacketRuntime1514 runtime;')
    common = common[:pos] + packet + common[pos:]
    unit = (GAME / OWNER.parent / 'extended_owner_packet.c').read_text()
    (tmp / 'selected-source-v24.c').write_text(
        common + 'extern f32 D_800A5E08;\n' + unit[unit.index('/* Extended descriptor fields'):])
    with patch.object(native, 'O', tmp), patch.object(native, 'B', ROOT), patch.object(native, 'R', ROOT):
        native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
