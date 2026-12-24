"""Check the packed motion callback and its linked position and damping helpers."""
from contextlib import redirect_stdout
import csv
import io
import itertools
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_packed_motion_1516a648_match as spec
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.check_game_data_layout import audit_layout
from tools.pad_generated_object import parse_object
from tools.tests import game_packed_motion_1516a648_native as native
from tools.tests import game_packed_motion_1516a648_oracle as g

GAME = ROOT / 'conker'
SCALERS = (0x1516F8EC, 0x1516F91C)


class Connected(g.Oracle):
    def record_call(self, target):
        if target in SCALERS:
            self.calls.append((target, tuple(self.arguments(2))))
        else:
            super().record_call(target)


def connected(words, elf, rom):
    helpers = {}
    for addr, size in [(g.UPDATE, 136), (g.CONTACT, 56), (SCALERS[0], 48), (SCALERS[1], 48)]:
        i = elf_slot_offset(elf, addr, size)
        start = addr - 0x15000000 + 0x2D4B0
        code = elf[i:i+size]
        assert code == rom[start:start+size]
        helpers.update(zip(range(addr, addr+size, 4), struct.unpack(f'>{size//4}I', code)))
    count = 0
    speeds = (-32768, -1, 0, 1, 32767)
    for ticks, vx, vz, answer, y, phase in itertools.product(
            (0, 1, 7, 0xFFFFFFFF, 0x80000000), speeds, speeds, (-11, 0, 1000), (-200, 0, 500), (0, 8)):
        c = g.Case(1, 255, ticks, y, -301, answer, 0, phase, count % 3)
        memory = g.fixture(c)
        for off, speed in [(38, vx), (40, vz)]:
            g.put(memory, g.OBJ+off, speed & 65535, 2)
        want, calls, result = g.reference(c, memory)
        # Replace the reference model's two helper stubs with fixed-point arithmetic.
        bounce = y < answer + 10
        for coord, fraction, packed, speed in [(14, 42, 38, vx), (18, 43, 40, vz)]:
            value = g.signedword(memory, g.OBJ+coord)*256 + memory[g.OBJ+fraction] + speed*ticks
            g.put(want, g.OBJ+coord, (value >> 8) & 65535, 2)
            want[g.OBJ+fraction] = value & 255
            if bounce:
                g.put(want, g.OBJ+packed, (speed*230 >> 8) & 65535, 2)
        calls[1] = (g.HEIGHT, (g.u32(g.signedword(want, g.OBJ+14)), g.u32(y),
                               g.u32(g.signedword(want, g.OBJ+18)), 0))
        if bounce:
            g.put(want, g.MARK, 0)
            calls.extend((addr, (g.OBJ, 230)) for addr in SCALERS)
        model = Connected(words, c, connected=helpers, memory=memory)
        model.run()
        assert model.calls == calls and model.r[2] == result
        assert g.public(model.memory) == g.public(want)
        count += 1
    print(count, 'connected cases passed')


def verify(tmp):
    source = (GAME / 'src/game/generated_197120.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == spec.NAME for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    i, size = symbols[spec.NAME]['value'], symbols[spec.NAME]['size']
    assert size == 292
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    assert relocs == {int(k): [tuple(x) for x in v] for k, v in spec.PIN['refs'].items()}
    words = list(bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, spec.ENTRY, 296)
    assert struct.pack('>73I', *words) + bytes(4) == elf[offset:offset+296] == rom[spec.ROM:spec.ROM+296]
    assert audit_layout(GAME / 'build/conker.us.elf', GAME)['exact']
    assert struct.unpack_from('>I', rom, 0x231660+7*4)[0] == spec.ENTRY
    visits = set()
    for i, (timer, alpha, ticks, mutation) in enumerate(itertools.product(
            (0, 1), range(256), (0, 1, 64, 0xFFFFFFFF), range(4))):
        answer = (-11, 0, 32767, 0x7FFFFFFF)[alpha % 4]
        c = g.Case(timer, alpha, ticks, -123, 301, answer, mutation, (i & 1)*8, i % 3)
        model = g.Oracle(words, c)
        model.run()
        want, calls, result = g.reference(c, model.initial)
        assert g.public(model.memory) == g.public(want) and model.calls == calls and model.r[2] == result
        visits.update(model.visits)
    # Both active branches load velocity in the delay slot and jump to
    # 0x1516A6E0. The completion path jumps past the duplicate load too.
    assert set(range(spec.ENTRY, spec.ENTRY+size, 4)) - visits == {0x1516A6DC}
    print(i+1, 'modeled cases passed, words visited', len(visits))
    connected(words, elf, rom)
    (tmp / 'selected-source.c').write_text(source)
    with patch.object(spec, 'out', tmp), redirect_stdout(io.StringIO()):
        report = native.main()
    print(report['profiles'])


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
