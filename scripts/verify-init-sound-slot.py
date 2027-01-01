"""Check the Init sound slot allocator with current Game and Init callers."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_actor_audio_handle_15060778_native as native
from tools.tests import game_sound_slot_10010be8_oracle as guest
from verify_ido_slots import payload

GAME = ROOT / 'conker'
NAME = 'func_10010BE8'
OWNER = 'build/src/init_EB00.c.o'


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f' -o {OWNER}.compact ' in line]
    raw = tmp / 'sound.o'
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    a, refs = payload(raw, NAME)
    b, sites = payload(GAME / OWNER, NAME)
    assert len(a) == len(b) == 656 and len(refs) == len(sites) == 23
    assert a[:4] == b[:4] == bytes.fromhex('27bdffb0')
    offsets = [i for i in range(0, 656, 4)
               if a[i:i+4] != b[i:i+4] or refs.get(i) != sites.get(i)]
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    # The only schedule-independent difference is the home of &slot->unk8
    # around alCents2Ratio. Both streams spill and reload t2 as a pair.
    assert refs == sites and offsets == [0x234, 0x23C]
    assert ('R_MIPS_26', 'alCents2Ratio') in refs[0x230]
    for data, home in ((a, 48), (b, 56)):
        words = struct.unpack('>164I', data)
        assert words[105] == 0x260A0008  # addiu t2,s0,8
        assert words[141] == (0xAFAA0000 | home)
        assert words[143] == (0x8FAA0000 | home)
        assert words[154] == 0xAFAA001C  # eighth argument
    assert len(rows) == 2 and offsets == [int(r['offset'], 0) for r in rows]
    for i, row in zip(offsets, rows):
        assert row['omit'] == 'false' and not row['insert_after']
        for field, data, rel in [('expected', a, refs), ('replacement', b, sites)]:
            assert int(row[field], 0) == struct.unpack_from('>I', data, i)[0]
            assert row[field + '_relocations'] == (
                ';'.join(':'.join(x) for x in rel.get(i, [])) or '-')

    symbols = guest.symbols()
    retail = list(struct.unpack('>164I', (GAME / 'conker.us.bin').read_bytes()[0x10BE8:0x10E78]))
    assert guest.words(GAME / OWNER, symbols) == retail
    cases = guest.cases()
    for words in (guest.words(raw, symbols), retail):
        seen = set()
        for case in cases:
            machine = guest.Oracle(words, guest.fixture(case), case)
            machine.run()
            guest.check(machine, case)
            seen.update(machine.visits)
        covered = len(seen.intersection(range(guest.ENTRY, guest.ENTRY + 656, 4)))
        assert len(cases) >= 2160 and covered >= 162
        print(len(cases), 'guest cases,', covered, 'words exercised')

    # Reuse the original fixture with the current allocator and both callers.
    folder = tmp / 'public-audit'
    folder.mkdir()
    for name, unit in [('game', 'game_83300'), ('init', 'init_EB00')]:
        (folder / (name + '-proposal.c')).write_bytes((GAME / 'src' / (unit + '.c')).read_bytes())
    native.out = tmp
    native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
