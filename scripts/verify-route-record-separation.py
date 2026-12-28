"""Verify the direct Game separation query with the Note 1540 reference model."""
import itertools
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests import test_game_record_separation_query as model

UNIT = 'src/game/generated_B3020.c'
NAME = 'func_150882E4'
ENTRY = 0x150882E4


def cases():
    for phase in (0, 8):
        yield 3, 0, 0, 0, 4, 0, False, phase
    for n, p, pair, h, phase in itertools.product(
            range(256), (0, 3), ((0, 0), (127, 1)), (0, 2), (0, 8)):
        yield n, 0, *pair, p, h, True, phase
    for n, i, pair, p, h, phase in itertools.product(
            (3, 16, 127), (0, 3, 127), model.PAIRS[:4], (1, 2, 4, 5), range(8), (0, 8)):
        yield n, i, *pair, p, h, True, phase


def guest(code):
    words = struct.unpack('>51I', code)
    seen = set()
    for case in cases():
        memory, args = model.fixture(*case)
        result, reads = model.reference(memory, args)
        cpu = model.SeparationOracle(words, memory, args, case[-1]).run()
        assert (cpu.r[2], cpu.memory, cpu.setter_reads) == (result, memory, reads), case
        assert not cpu.setter_writes and not cpu.calls
        assert all(cpu.r[i] == cpu.before[i] for i in (*range(16, 24), 28, 29, 30, 31))
        seen.update(cpu.visits)
    assert set(range(ENTRY, ENTRY+204, 4)) <= seen


def native(tmp):
    text = (GAME/UNIT).read_text()
    start = text.index('u32 '+NAME+'(u32 recordIndex, u32 idOffset) {')
    body = text[start:text.index('\n}', start)+2]
    harness = tmp/'driver.c'
    harness.write_text(model.native_driver())
    path, exe = tmp/'test.c', tmp/'test'
    for old, new in [('', ''), ('!= recordIndex', '== recordIndex'),
                     ('distance << 8', 'distance << 7'), ('i < D_800D2398', 'i + 1 < D_800D2398'),
                     ('(s8 *)(candidate', '(u8 *)(candidate')]:
        assert not old or body.count(old) == 1
        path.write_text(model.HEADER+body.replace(old, new))
        for opt in (['-O2'] if old else ['-O0', '-O2', '-O3']):
            subprocess.run(native_command(opt)+['-mstackrealign', path, harness, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=180).returncode == (23 if old else 0), old


def verify(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '--function-object '+NAME+'=' not in plan
    obj = tmp/'raw.o'
    pre, = [shlex.split(line) for line in plan.splitlines() if line.endswith(' > build/'+UNIT)]
    with (tmp/'route.c').open('wb') as stream:
        subprocess.run(pre[:-2], cwd=GAME, stdout=stream, check=True)
    subprocess.run(cmd[:-2]+[obj, tmp/'route.c'], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 204 and len(refs) == 4 and (raw, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    linked = struct.pack('>51I', *bound_blob(raw, refs, symbols, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, 204)
    assert linked == elf[at:at+204] == rom[0xB5794:0xB5860]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    for address, site in [(0x1509E3DC, 0x1509E524-0x14FD2B50)]:
        size, = [row[2] for _, name, row, _ in symbol_rows(elf) if name == f'func_{address:08X}']
        offset = address-0x14FD2B50
        pos = elf_slot_offset(elf, address, size)
        assert offset <= site < offset+size
        assert elf[pos:pos+size] == rom[offset:offset+size] and rom[site:site+4] == jal
    guest(linked)
    native(tmp)
    print(NAME, '51 direct words, four bindings, one caller,', len(list(cases())), 'guest cases, 115457 cases per native profile')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
