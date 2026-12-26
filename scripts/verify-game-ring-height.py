"""Exercise the linked ring height callback and the current native C body."""
import struct
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_record_height_response_match as height


def main():
    source = (ROOT / height.SOURCE).read_text()
    start = source.index('s32 func_15148BA4(u8 *actor) {')
    body = source[start:source.index('\n}', start) + 2]
    screen = height.screen
    _, functions = height.timer.slot_records(ROOT)
    linked = functions[screen.FUNCTION]
    retail = list(struct.unpack_from('>143I', (ROOT / 'conker/conker.us.bin').read_bytes(), screen.ROM))
    suite = height.GameRecordHeightResponseMatchTests
    with tempfile.TemporaryDirectory(dir=ROOT / 'conker/build') as directory:
        out = Path(directory)
        # Keep the original unguarded emission as the third comparison in the historical oracle.
        _, original = screen.compile_candidate(ROOT, out, 'historical', body=screen.SELECTED)
        case = suite()
        case.root = ROOT
        case.path = case.out = out
        case.words, case.retail, case.raw = linked, retail, original
        case.assertEqual(linked, retail)
        case.assertEqual(screen.normalize(original), retail)
        case.assertNotIn(',func_15148BA4,', (ROOT / 'conker/retail_word_patches.us.csv').read_text())
        declarations = screen.DECLARATIONS + '\ntypedef MotionRecord15148AF4 RingRecords[];\n'
        with patch.object(screen, 'DECLARATIONS', declarations), patch.object(screen, 'SELECTED', body):
            for name in sorted(dir(suite)):
                if name.startswith(('test_02_', 'test_03_', 'test_04_', 'test_08_', 'test_09_')):
                    getattr(case, name)()
                    print('PASS', name, flush=True)


if __name__ == '__main__':
    main()
