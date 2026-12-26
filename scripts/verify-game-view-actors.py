"""Verify the installed actor display pass using the Note 2867 callback fixtures."""
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from unittest.mock import patch
from tools import experiments

# Only import the independent fixtures. The historical replay module requires
# the original preflight receipt and nine guards, neither used in this test.
with patch.object(experiments, 'game_view_actor_display_pass_151135c4_match', None, create=True):
    from tools.tests import game_view_actor_display_pass_151135c4_guest as guest
    from tools.tests import game_view_actor_display_pass_151135c4_native as native


def main():
    obj = 'build/src/game/generated_13D350.c.o'
    name = 'func_151135C4'
    check_compiler({obj: [(name, 528, 23)]})
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    offset = elf_slot_offset(elf, guest.ENTRY, 528)
    start = guest.ENTRY - 0x14FD2B50
    retail = (GAME / 'conker.us.bin').read_bytes()[start:start + 528]
    slot = payload(GAME / obj, name)
    assert struct.pack('>132I', *guest.bound(*slot, symbols)) == retail == elf[offset:offset + 528]

    visited = set()
    cases = list(guest.cases())
    for case in cases:
        bindings, _ = guest.context(case)
        run = guest.verify(guest.bound(*slot, bindings), case, bindings)
        visited.update(run.visits)
    assert set(range(guest.ENTRY, guest.ENTRY + 528, 4)) <= visited

    src = (GAME / 'src/game/generated_13D350.c').read_text()
    i = src.index('Gfx *func_151135C4(Gfx *gfx, s32 mode, s16 view) {')
    body = src[i:src.index('\n}', i) + 2]
    driver, expected = native.program()
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        target, main_file, exe = (Path(tmp) / n for n in ('target.c', 'driver.c', 'test'))
        target.write_text(native.BASE + body)
        main_file.write_text(native.BASE + driver)
        for flags in (['-O0'], ['-O2'], ['-O3'], ['-O2', '-flto']):
            cmd = native.native_command(flags[0]) + flags[1:]
            subprocess.run([*cmd, target, main_file, '-o', exe], cwd=GAME.parent, check=True)
            assert struct.unpack('<I', subprocess.check_output([exe])) == (expected,)
    print(f'View actors passed {len(cases)} guest and {expected * 4} native cases')


if __name__ == '__main__':
    main()
