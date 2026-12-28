"""Check the signed cash fade, the remaining MULTU exchange and the retail caller."""
import csv
from pathlib import Path
import runpy
import shlex
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.tests import game_attached_cash_label_native as native
from tools.tests import game_attached_cash_label_oracle as guest

NAME = 'func_151D7000'
OBJ = 'build/src/game/generated_203E20.c.o'


def compile_owner(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f' -o {OBJ}.compact ' in line]
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert len(raw) == len(fitted) == 204 and refs == bindings and len(refs) == 6
    assert raw[:88] == fitted[:88] and raw[92:] == fitted[92:] and 88 not in refs
    assert raw[88:92].hex() == '01040019' and fitted[88:92].hex() == '00880019'
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        row, = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert row['filename'] == 'generated_203E20' and int(row['offset'], 0) == 88
    assert int(row['expected'], 0) == 0x01040019 and int(row['replacement'], 0) == 0x00880019
    assert row['omit'] == 'false' and not row['insert_after']
    return obj, row


def controls(body):
    # Keep the historical fixture's nine controls effective on today's signed local.
    changes = {
        'duration': ('*(s16 *)(owner + 0xE)', '*(u16 *)(owner + 0xE)'),
        'threshold': ('*(s16 *)(label + 0xC)', '*(u16 *)(label + 0xC)'),
        'clamp': ('if (opacity < 0)', 'if (0)'),
        'record': ('*(s32 *)(label + 8)', '*(s32 *)(*(u8 **)(owner + 0x48) + 8)'),
        'identity': ('actor[0x3B]', 'actor[0x3C]'),
        'color': ('50, 125, 28', '50, 126, 28'),
        'flags': ('0x109', '0x108'),
        'return': ('return func_15042E3C', 'return !!func_15042E3C'),
    }
    variants = {name: body.replace(old, new) for name, (old, new) in changes.items()}
    variants['amount'] = body.replace('    s16 opacity;', '    s16 opacity;\n    s32 cached;').replace(
        '*(s32 *)(label + 8)', 'cached').replace(
        '    func_150432CC', '    cached = *(s32 *)(label + 8);\n    func_150432CC')
    assert len(set(variants.values()) | {body}) == 10
    return variants


def verify(tmp):
    obj, row = compile_owner(tmp)
    guest.configure(GAME.parent, tmp, obj)
    sections, _ = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))['read_elf'](
        (GAME / 'build/conker.us.elf').read_bytes())
    assert sections['.game'][1] == guest.rom[0x2d4b0:0x2275e0]
    words = guest.raw_words()
    assert [i for i, (a, b) in enumerate(zip(words, guest.truth)) if a != b] == [22]
    # Replay the original helper chain with the current manifest and fresh owner.
    seen = set()

    class Coverage(guest.Oracle):
        def run(self):
            result = super().run()
            seen.update(self.visits)
            return result

    with patch.object(guest.source, 'NEW_GUARDS', [row]), patch.object(guest, 'Oracle', Coverage):
        report = guest.run_connected()
    # Word 14 duplicates the delay-slot load at 11. The taken branch lands at
    # 15 and the early return at 12 skips it on both rejection paths.
    assert guest.truth[11] == guest.truth[14] == 0x84a4000e
    assert set(range(guest.ENTRY, guest.ENTRY+204, 4)) - seen == {guest.ENTRY+56}
    assert report['callback_reachable_words'] == 50 and report['parent_reachable_words'] == 35
    assert report['connected_original_helper_words'] == 329 and report['return_word_consumed']
    text = (GAME / 'src/game/generated_203E20.c').read_text()
    body = text[text.index('/* Draw the live attached cash'):text.index('\n}', text.index('s32 '+NAME+'('))+2]
    headers = '#include <ultra64.h>\n' + text[text.index('void func_150432CC'):text.index('extern Gfx')]
    with patch.object(native, 'controls', controls):
        results = native.run_native(GAME.parent, tmp, headers + body)
    assert len(results['rows']) == 3
    print(report['root_cases'], 'guest cases,', report['parent_cases'], 'caller cases,',
          results['rows'][0]['baseline_cases'], 'native cases per profile, 9 controls')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
