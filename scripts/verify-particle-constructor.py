"""Check the installed particle constructor without the historical store swap."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_particle_payload_150b3f5c_match as packet
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_particle_payload_150b3f5c_guest as guest
from tools.tests import game_particle_payload_150b3f5c_native as native

C = ROOT/'conker'
SOURCE = 'src/game/generated_E1280.c'


def verify(private=None):
    name = packet.FUNCTION
    obj = 'build/'+SOURCE+'.o'
    source = private/'generated_E1280.c' if private else C/SOURCE
    ledger = private/'guards.csv' if private else C/'retail_word_patches.us.csv'
    padded = private/'generated_E1280.o' if private else C/obj
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    symbols = {n: v[1] for _, n, v, _ in symbol_rows(elf) if n}
    assert symbols[name] == guest.ENTRY
    assert f',{name},' not in ledger.read_text()
    with tempfile.TemporaryDirectory(dir=C/'build') as directory:
        tmp = Path(directory)
        if private:
            raw = Path(str(padded)+'.compact')
        else:
            dry = subprocess.check_output(['make', '-nB', obj], cwd=C, text=True)
            cmd, = [shlex.split(line) for line in dry.splitlines()
                    if line.startswith('../ido/') and line.endswith(' '+SOURCE)]
            raw = tmp/'raw.o'
            cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
            subprocess.run(cmd, cwd=C, check=True)
        code, refs = payload(raw, name)
        assert (code, refs) == payload(padded, name)
        assert len(code) == 396 and len(refs) == 7
        words = bound_blob(code, refs, symbols)
        offset = elf_slot_offset(elf, guest.ENTRY, len(code))
        retail = (C/'conker.us.bin').read_bytes()[0xE140C:0xE1598]
        assert struct.pack('>99I', *words) == elf[offset:offset+396] == retail
        visits = set()
        for count, case in enumerate(guest.cases(), 1):
            initial = guest.fixture(case, symbols)
            machine = guest.Oracle(words, initial, case, s=symbols)
            machine.run()
            guest.check(machine, initial, case, symbols)
            visits.update(machine.visits)
        assert count == 156 and all(guest.ENTRY+4*i in visits for i in range(99))
        print(count, 'guest cases, 99 words covered')
        text = source.read_text()
        assert packet.MANIFEST['declarations'] in text
        start = text.index('/* Create the particle payload')
        end = text.index('\n}', start)+2
        native.main(body=text[start:end]+'\n', output=tmp)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
