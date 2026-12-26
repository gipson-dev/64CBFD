"""Verify the selected position sprite callback against retail and SDK32 fixtures."""
import json
import struct
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_selected_vertex_sprite_match as sprite
from tools.tests.test_game_actor_timer_callbacks_match import slot_records


def main():
    source = (ROOT / 'conker/src/game/generated_1B8F40.c').read_text()
    start = source.index('s32 func_1518C57C(')
    body = source[start:source.index('\n}', start) + 2]
    historical_controls = sprite.native.controls

    def controls():
        primary, helper = historical_controls()
        primary['wrong_stride'] = body.replace('[5]', '[4]')
        primary['wrong_height'] = body.replace('descriptor.y = (s32)height;',
                                               'descriptor.y = (s32)(height + 1.0f);')
        return primary, helper

    case = sprite.SelectedVertexSpriteTests()
    case.rom = (ROOT / sprite.match.ROM_IMAGE).read_bytes()
    _, functions = slot_records(ROOT)
    targets = sprite.candidate.TARGETS
    case.words = [functions[t['function']] for t in targets]
    case.retail = [list(struct.unpack_from('>%dI' % t['words'], case.rom, t['rom'])) for t in targets]
    case.assertEqual(case.words, case.retail)
    case.assertNotIn(',func_1518C57C,', (ROOT / 'conker/retail_word_patches.us.csv').read_text())
    # Rebind the fitted objects independently of the ELF for the third execution path.
    owners = ['game/generated_1B8F40', 'game_1944C0']
    case.raw = [sprite.match.bound_blob(
        *sprite.match.function_blob(ROOT / ('conker/build/src/' + unit + '.c.o'), i),
        sprite.g.symbols()) for i, unit in enumerate(owners)]
    case.assertEqual(case.raw, case.retail)
    with tempfile.TemporaryDirectory(dir=ROOT / 'conker/build') as directory:
        case.out = Path(directory)
        case.test_02_signed_selection_height_random_and_connected_helpers()
        case.test_05_actual_table_and_six_argument_dispatch_window()
        with patch.object(sprite.candidate, 'PRIMARY', body), patch.object(sprite.native, 'controls', controls):
            case.test_07_SDK_native32_and_effective_negative_controls()
        for receipt in sorted(case.out.glob('match-*.json')):
            print(receipt.stem, json.loads(receipt.read_text()))


if __name__ == '__main__':
    main()
