"""Verify the selected motion callback, its two FPR guards and its native alias."""
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments import game_motion_target_clamp_guard_match as motion
from tools.tests import game_motion_target_clamp_native as native


def verify(folder):
    owner = 'build/src/game/generated_10CD70.c.o'
    plan = subprocess.check_output(['make', '-Bn', owner], cwd=GAME, text=True)
    selected = owner + '.motion.compact'
    assert '--function-object ' + motion.FUNCTION + '=' + selected in plan
    command, = [shlex.split(line) for line in plan.splitlines() if ' -o ' + selected + ' ' in line]
    assert '-DRETAIL_FUNC_150DFCA8' in command
    raw = folder / 'selected.o'
    subprocess.run(command[:-2] + [raw, command[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, motion.FUNCTION)
    fitted, bindings = payload(GAME / owner, motion.FUNCTION)
    assert len(code) == len(fitted) == 252 and bindings == refs
    assert refs[0x70] == [('R_MIPS_LO16', 'D_800A0FA4')]
    differences = {4*i: (a, b) for i, (a, b) in enumerate(zip(
        struct.unpack('>63I', code), struct.unpack('>63I', fitted))) if a != b}
    assert differences == {0x70: (0xC4200000, 0xC42E0000), 0x78: (0x46000007, 0x46007007)}

    # Compile the selected definition with the real alias header. Other owner
    # functions have unrelated implicit declarations under native GCC.
    assert motion.BLOCK in (GAME.parent / motion.SOURCE).read_text()
    text, cases, controls = native.harness()
    assert cases == 1152 and len(controls) == 9
    src = folder / 'motion.c'
    src.write_text(text.replace('root_selected', motion.FUNCTION))
    for opt in ('-O0', '-O2', '-O3'):
        exe = folder / 'motion'
        subprocess.run(native.native_command(opt) + ['-fno-strict-aliasing', '-ffp-contract=off',
                       '-include', GAME / 'include/cbfd_function_names.h', src, '-o', exe],
                       cwd=GAME.parent, check=True)
        assert ' T updateVerticalTargetVelocity\n' in subprocess.check_output(['nm', exe], text=True)
        subprocess.run([exe], check=True, timeout=60)
    print('61 direct words, 2 register guards, 1152 native cases and 9 controls per profile')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
