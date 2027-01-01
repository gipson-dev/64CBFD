"""Replay linked actor timer checks against the current unguarded US build."""
import os
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload


def verify(temp):
    os.environ['CBFD_LINKED_TIMER_CURRENT'] = '1'
    os.environ['CBFD_LINKED_TIMER_150DFEFC_OUT'] = str(temp)
    from tools.experiments import game_linked_timer_150dfefc_match as source
    from tools.tests import game_linked_timer_150dfefc_models as guest
    from tools.tests import game_linked_timer_150dfefc_native as native
    from tools.tests import game_linked_timer_150dfefc_caller as caller
    from tools.tests import game_linked_timer_150dfefc_faults as faults

    unit = 'src/game/generated_10CD70.c'
    obj = 'build/' + unit + '.o'
    check_compiler({obj: [(source.FN, 964, 22)]})
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if ' -o ' + obj + '.compact ' in line)
    raw = temp / 'timer.o'
    subprocess.run([*cmd[:-2], raw, unit], cwd=GAME, check=True)
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()

    def retail(addr, offset, length):
        pos = source.elf_slot_offset(elf, addr, length)
        blob = rom[offset:offset + length]
        assert elf[pos:pos + length] == blob
        return blob

    target = retail(source.ENTRY, 0x10D3AC, 964)
    table = retail(0x8008A4E8, 0x22EFA8, 81 * 4)
    assert struct.unpack_from('>I', table, 80 * 4)[0] == source.ENTRY
    (temp / 'original-table.bin').write_bytes(table)
    (temp / 'original-caller.bin').write_bytes(retail(0x15149264, 0x176714, 180))
    programs = [struct.unpack('>241I', target)]
    for path in (raw, GAME / obj):
        words = tuple(source.bound_blob(*payload(path, source.FN), source.SYMBOLS))
        assert words == programs[0]
        programs.append(words)
    text = (GAME / unit).read_text()
    start = text.rindex('typedef struct {', 0, text.index('} LinkedEffectState150DFEFC;'))
    end = text.index('\n}', text.index('void func_150DFEFC(struct260 *base)')) + 2
    body = text[start:end]
    (temp / 'selected-source.c').write_text(body)
    with patch.object(guest, 'streams', lambda: tuple(programs)), patch.object(source, 'BODY', body):
        guest.main(direct=True)
        caller.main()
        faults.main()
        native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as directory:
        verify(Path(directory))
