"""Check the height-sampled region emitter against the US image and native SDK."""
from contextlib import ExitStack
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments import game_region_emitter_151a5660_recovery as source
from tools.tests import game_region_emitter_151a5660_oracle as guest
from tools.tests import game_region_emitter_151a5660_native as native
from tools.tests import game_region_emitter_151a5660_callers as callers
from tools.tests import game_region_emitter_151a5660_return_range as ranges
from tools.tests import game_region_emitter_151a5660_prefix_proof as prefix
from tools.tests import game_region_emitter_151a5660_proof as iteration

GAME = ROOT / 'conker'
OWNER = 'build/src/game/generated_1D2B10.c.o'


def verify_iteration(raw, retail):
    """Prove the emitted loop directly, including operand order and the full height result."""
    report = iteration.prove(raw, retail)
    assert report['paths'] == 42
    # Positive control from the original loop proof. Swap t8 and t9 only in
    # general-purpose register operands of the verified loop instructions.
    renamed = list(raw)
    for shift, indices in (
        (21, (82, 180, 337, 341)),
        (16, (81, 82, 83, 158, 164, 178, 232, 234, 235, 335, 337, 338, 373, 377, 378, 383)),
        (11, (234,)),
    ):
        for index in indices:
            assert (raw[index] >> shift) & 31 in (24, 25)
            renamed[index] ^= 1 << shift
    assert iteration.prove(renamed, retail)['paths'] == report['paths']
    controls = (
        ('first radius product', 153, 0x46080282, 0x46004282),
        ('second radius product', 166, 0x46060202, 0x46003202),
        ('height branch', 294, 0x50400005, 0x54400005),
        ('fallback coordinate', 302, 0xE7B400C0, 0xE7B400C4),
        ('loop decrement', 385, 0x461C3481, 0x461C3480),
        ('lifetime divisor', 337, 0x27190001, 0x27190002),
    )
    for name, index, expected, replacement in controls:
        changed = list(raw)
        assert changed[index] == expected, name
        changed[index] = replacement
        try:
            iteration.prove(changed, retail)
        except (AssertionError, ValueError):
            continue
        raise AssertionError(f'Ineffective iteration control {name}')
    print(f"Verified {report['paths']} loop paths and {len(controls)} negative controls")


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == source.NAME]
    assert not rows, 'Region emitter must compile without guards'
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(s) for s in plan.splitlines() if f' -o {OWNER}.compact ' in s]
    obj = tmp / 'qualified.o'
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, source.NAME)
    fit, bindings = payload(GAME / OWNER, source.NAME)
    assert len(code) == len(fit) == 1612 and len(refs) == len(bindings) == 36
    assert code == fit and refs == bindings
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    streams = dict(retail=source.retail(), raw=bound_blob(code, refs, symbols),
                   padded=bound_blob(fit, bindings, symbols))
    assert streams['raw'] == streams['padded'] == streams['retail']
    expected = struct.pack('>403I', *streams['retail'])
    pos = elf_slot_offset(elf, source.ENTRY, 1612)
    assert expected == elf[pos:pos+1612]
    (tmp / 'retail.bin').write_bytes(expected)
    live = (GAME / cmd[-1]).read_text()
    begin = live.index('void ' + source.NAME + '(')
    body = live[begin:live.index('\n}', begin)+2]
    assert source.PIN['declarations'].strip() in live
    with ExitStack() as stack:
        for module in (guest, native, callers, ranges, prefix, iteration):
            stack.enter_context(patch.object(module, 'O', tmp))
        stack.enter_context(patch.dict(source.PIN, body=body))
        stack.enter_context(patch.object(source, 'programs', lambda: streams))
        stack.enter_context(patch.object(source, 'installed',
                                         lambda: body in (ROOT / source.SOURCE).read_text()))
        verify_iteration(streams['raw'], streams['retail'])
        for module in (ranges, prefix, guest, callers, native):
            module.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
