"""Verify live configurable particle code and the remaining guarded schedule."""
import contextlib
import csv
import io
import json
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_configurable_particle_15175390_match as source
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_configurable_particle_15175390_callers as callers
from tools.tests import game_configurable_particle_15175390_match_oracle as checks
from tools.tests import game_configurable_particle_15175390_native as native

GAME = ROOT / 'conker'
UNIT = 'src/game/generated_1A20A0.c'
OBJ = 'build/' + UNIT + '.o'


def previous_allocation(code):
    """Map particle scheduling and temporary fields to Note 2445's certified IDO input."""
    words = list(struct.unpack('>370I', code))
    # The ground and fixed-height paths issue mtc1 in their taken delay
    # slots. The randomized path issues it at word 174. Each reaches word
    # 175 with spawnX in f18. The previous schedule loaded slot into t7
    # instead. Neither value is used before the other is ready.
    assert words[160:164] == [0x1000000E, 0x44939000, 0x5160000C, 0x44939000]
    assert words[171:175] == [0x15800002, 0, 0x0007000D, 0x44939000]
    assert words[180] == 0x8FAF00BC
    # Map the independent conversions and non-overlapping field stores
    # back to the certified order. Keep the RNG call at 188, moving the
    # final coordinate store into its delay slot in place of state91.
    order = (180, 174, 175, 176, 181, 182, 177, 184, 185, 178, 179, 189, 183, 186, 188, 187)
    assert sorted(order) == list(range(174, 190))
    words[161] = words[163] = words[180]
    words[174:190] = [words[i] for i in order]
    fields = {
        16: [0x68, 0x70, 0x74, 0x78, 0x80, 0x84, 0x88, 0x8C, 0x94, 0x98,
             0x120, 0x124, 0x13C, 0x144, 0x240, 0x264, 0x304, 0x308, 0x310,
             0x440, 0x444, 0x448, 0x454, 0x4C8, 0x4CC, 0x4D0, 0x4D4, 0x538, 0x53C],
        21: [0x78, 0x84, 0x88, 0x94, 0x12C, 0x168, 0x26C, 0x314, 0x53C, 0x550, 0x554],
        11: [0x74, 0x78, 0x80, 0x84, 0x8C, 0x94, 0x98, 0x550],
    }
    for shift, offsets in fields.items():
        for offset in offsets:
            mapping = {9: 11, 10: 9, 11: 10} if offset < 0xA0 else {9: 10, 10: 9}
            i = offset // 4
            reg = words[i] >> shift & 31
            words[i] ^= (reg ^ mapping[reg]) << shift
    # The view base and offset also trade sides in the unsigned addition.
    assert words[0xA0//4] == 0x012B1021
    words[0xA0//4] = 0x014B1021
    return struct.pack('>370I', *words)


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and f' -o {OBJ}.compact ' in line]
    raw, fitted = tmp/'selected.o', tmp/'guarded.o'
    subprocess.run([*cmd[:-2], raw.relative_to(GAME), UNIT], cwd=GAME, check=True)
    fitted.write_bytes((GAME/OBJ).read_bytes())
    text = (GAME/UNIT).read_text()
    start = text.index('void ' + source.NAME + '(')
    preamble = text[:text.index('/* Recovered routine and remaining placeholders')]
    body = text[start:text.index('\n}', start)+2]
    (tmp/'selected.c').write_text(preamble + '/* Recovered routine and remaining placeholders */\n' + body + '\n')
    code, refs = source.payload(raw, source.NAME)
    target, sites = source.payload(fitted, source.NAME)
    assert len(code) == len(target) == 1480 and len(refs) == len(sites) == 27
    baseline = previous_allocation(code)
    # The historical normalizer checks its complete input hash and named bindings.
    assert source.normalize(baseline, refs) == (target, sites)
    words = source.bound_blob(target, sites)
    source.qualify(source.bound_blob(baseline, refs), words)
    # The historical query proof names t1 explicitly. Check its new t2 reloads
    # and consuming branch directly before replaying the live, unmapped body.
    for offset, expected in ((0x240, 0x8FAA00F0), (0x264, 0x8FAA00F0), (0x26C, 0x15400006)):
        assert struct.unpack_from('>I', code, offset)[0] == expected
    elf = (GAME/'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, source.ENTRY, 1480)
    rom = (GAME/'conker.us.bin').read_bytes()
    assert struct.pack('>370I', *words) == elf[pos:pos+1480] == rom[source.ROM:source.ROM+1480]
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == source.NAME]
    changed = [i for i in range(0, 1480, 4)
               if (code[i:i+4], refs.get(i)) != (target[i:i+4], sites.get(i))]
    assert len(changed) == 191 and [int(row['offset'], 0) for row in rows] == changed
    for i, row in zip(changed, rows):
        assert row['omit'] == 'false' and not row['insert_after'] and not row['insert_after_relocations']
        for field, body, bindings in [('expected', code, refs), ('replacement', target, sites)]:
            assert int(row[field], 0) == struct.unpack_from('>I', body, i)[0]
            assert row[field+'_relocations'] == (','.join(':'.join(x) for x in bindings.get(i, [])) or '-')
    with patch.object(source, 'OUT', tmp), patch.object(checks.g.source, 'OUT', tmp):
        # Reuse the guest cases, excluding the recovery fixture's fixed historical counts.
        with contextlib.redirect_stdout(io.StringIO()):
            checks.g.main()
        report = json.loads((tmp/'semantic-report.json').read_text())
        print({k: report[k] for k in ('semantic_cases', 'directed_source_cases',
              'source_guest_boundaries', 'retail_words_visited', 'retail_only_unwritten_cases')})
        print('Rejected source controls', checks.controls())
        callers.main()
        native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME/'build') as folder:
        verify(Path(folder))
