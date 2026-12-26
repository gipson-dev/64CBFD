"""Verify the 248-byte impact sprite frame and its remaining stride schedule."""
import json
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_selected_impact_sprite_match as sprite
from tools.tests.test_game_actor_timer_callbacks_match import slot_records


class Impact(sprite.SelectedImpactSpriteTests):
    def compare(self, c=sprite.g.Case()):
        # Explicit images select the retail 248-byte frame for all three paths.
        return super().compare(c, images=(self.retail, self.words, self.raw))


def main():
    root = ROOT / 'conker'
    unit = 'src/game/generated_1B8F40.c'
    source = (root / unit).read_text()
    start = source.index('s32 func_1518C69C(')
    body = source[start:source.index('\n}', start) + 2]
    historical_controls = sprite.native.controls

    def controls():
        variants = historical_controls()
        variants['wrong_stride'] = body.replace('[5]', '[4]')
        variants['wrong_height'] = body.replace('descriptor.y = (s32)height;',
                                                'descriptor.y = (s32)(height + 1.0f);')
        variants['live_positions'] = variants['live_positions'].replace(
            'positions = *(u8 **)', 'positions = *(f32 (**)[5])')
        return variants

    case = Impact()
    case.rom = (ROOT / sprite.match.ROM_IMAGE).read_bytes()
    elf = root / 'build/conker.us.elf'
    case.prepared = {'predecessor_elf': elf}
    image = elf.read_bytes()
    at = sprite.match.elf_slot_offset(image, sprite.g.COLORS, 768)
    sprite.g.COLORS_DATA = image[at:at + 768]
    case.retail = list(struct.unpack_from('>109I', case.rom, 0x1B9B4C))
    case.words = slot_records(ROOT)[1]['func_1518C69C']
    case.assertEqual(case.words, case.retail)
    with tempfile.TemporaryDirectory(dir='/tmp') as directory, tempfile.TemporaryDirectory(dir=root / 'build') as out:
        case.out = Path(out)
        obj = Path(directory) / 'sprite.o'
        plan = subprocess.run(['make', '-Bn', 'build/' + unit + '.o'], cwd=root,
                              capture_output=True, text=True, check=True).stdout
        cmd = next(shlex.split(line) for line in plan.splitlines()
                   if '/cc -c ' in line and line.rstrip().endswith(' ' + unit))
        subprocess.run(cmd[:-2] + [obj, unit], cwd=root, check=True)
        case.raw = sprite.match.bound_blob(*sprite.match.function_blob(obj, 0), sprite.g.symbols())
        expected = case.retail.copy()
        # Move only li a0,20. The owner store still precedes the signed index load.
        case.assertEqual(expected[67:70], [0x24040014, 0xA1590020, 0x820B002D])
        expected[67:70] = [expected[68], expected[69], expected[67]]
        case.assertEqual(case.raw, expected)
        seen = set()
        for count, sample in enumerate(sprite.g.cases(), 1):
            seen.update(case.compare(sample)[0].visits)
        case.assertTrue(all(sprite.g.ENTRY + 4 * i in seen for i in range(109)))
        print('Guest cases per body', count, flush=True)
        case.test_03_complete_original_helpers_and_actual_palette()
        case.test_04_fired_access_cuts_and_argument_homes()
        case.test_05_original_table_callback_window_and_skip()
        with patch.object(sprite.candidate, 'SELECTED', body), patch.object(sprite.native, 'controls', controls):
            case.test_07_SDK_native32_and_effective_controls()
        for receipt in sorted(case.out.glob('match-*.json')):
            print(receipt.stem, json.loads(receipt.read_text()))


if __name__ == '__main__':
    main()
