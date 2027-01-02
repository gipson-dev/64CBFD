"""Exercise the direct ring update through the guest oracle and the native32 fixture."""

import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_record_ring_update_match as ring

screen = ring.screen
game = ROOT / 'conker'
source = game / 'src/game/generated_204660.c'
elf = game / 'build/conker.us.elf'


class DirectRing(ring.GameRecordRingUpdateTests):
    def receipt(self, name, data):
        print(name, data)

    @classmethod
    def setUpClass(cls):
        cls.root = ROOT
        cls.directory = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.directory.cleanup)
        cls.path = Path(cls.directory.name)
        owner = tempfile.TemporaryDirectory(dir=game / 'build')
        cls.addClassCleanup(owner.cleanup)
        cls.out = Path(owner.name)
        section = cls.out / 'game.bin'
        subprocess.run(['mips-linux-gnu-objcopy', '-O', 'binary', '-j', '.game',
                        elf, section], check=True)
        cls.rom = (game / 'conker.us.bin').read_bytes()
        cls.retail = list(struct.unpack_from('>67I', cls.rom, screen.ROM))
        cls.words = list(struct.unpack_from('>67I', section.read_bytes(),
                                            screen.ENTRY - 0x15000000))
        if cls.words != cls.retail:
            raise AssertionError('Linked ring updater differs from retail')


if __name__ == '__main__':
    if len(sys.argv) == 3:
        source, elf = map(Path, sys.argv[1:])
    elif len(sys.argv) != 1:
        raise SystemExit('Expected optional source and ELF paths')
    text = source.read_text()
    start = text.index('s32 func_151D792C(u8 *owner) {')
    body = text[start:text.index('\n}', start) + 2]
    # Historical guard reconstruction tests use a frozen pre-conversion body.
    names = [name for name in dir(DirectRing) if name.startswith(
        ('test_02_', 'test_03_', 'test_04_', 'test_07_'))]
    if len(names) != 4:
        raise AssertionError(names)
    with patch.object(screen, 'SELECTED', body):
        suite = unittest.TestSuite(DirectRing(name) for name in names)
        result = unittest.TextTestRunner(verbosity=2).run(suite)
        sys.exit(not result.wasSuccessful())
