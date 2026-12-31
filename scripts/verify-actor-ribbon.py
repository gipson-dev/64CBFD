"""Verify the six-segment actor ribbon's IDO schedule and US bindings."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_151D014C'
OWNER = 'build/src/game/generated_1FA770.c.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f' -o {OWNER}.compact ' in line and '/cc -c ' in line]
    obj = tmp / 'ribbon.o'
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1956 and len(refs) == len(bindings) == 38
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == NAME]
    offsets = [i for i in range(0, 1956, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 350 and offsets == [int(row['offset'], 0) for row in rows]
    for row, i in zip(rows, offsets):
        assert row['omit'] == 'false' and not row['insert_after'] and not row['insert_after_relocations']
        for key, data, table in [('expected', raw, refs), ('replacement', fitted, bindings)]:
            assert int(row[key], 0) == struct.unpack_from('>I', data, i)[0]
            assert row[key + '_relocations'] == ('|'.join(':'.join(x) for x in table.get(i, [])) or '-')

    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}

    def linked(addr, size):
        start = elf_slot_offset(elf, addr, size)
        return elf[start:start+size]

    assert symbols[NAME] == 0x151D014C
    assert linked(0x8008A680, 4) == rom[0x22F140:0x22F144] == struct.pack('>I', symbols[NAME])
    assert linked(0x15149490, 80) == rom[0x176940:0x176990]
    target = linked(symbols[NAME], 1956)
    assert target == rom[0x1FD5FC:0x1FD5FC+1956]
    assert struct.pack('>489I', *bound_blob(fitted, bindings, symbols)) == target

    # The last seven floats are contiguous after removal of a duplicate 1/6.
    pool = sections(obj)['.rodata'][1]
    assert pool[116:] == linked(0x800AB050, 28) == rom[0x24FB10:0x24FB2C]
    pairs = [pos for pos, entries in refs.items() if entries[0][1] == '.rodata']
    assert len(pairs) == 14
    for i in range(7):
        hi, lo = pairs[2*i:2*i+2]
        assert refs[hi] == [('R_MIPS_HI16', '.rodata')]
        assert refs[lo] == [('R_MIPS_LO16', '.rodata')]
        assert raw[hi+2:hi+4] == bytes(2) and raw[lo+2:lo+4] == struct.pack('>H', 116+4*i)

    # Both false branches land at word 229. Only IDO's private spill runs
    # on both paths. Retail annuls the register transfer on fallthrough.
    words = struct.unpack('>489I', raw)
    truth = struct.unpack('>489I', target)
    assert words[225:227] == (0x45000003, 0xE7A800EC)
    assert truth[224:226] == (0x45020004, 0x44814000)
    assert words[0] == truth[0] == 0x27BDFEB8
    print('Verified actor ribbon, 489 words, 350 guards and seven literals')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
