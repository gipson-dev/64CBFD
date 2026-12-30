"""Verify the selector and camera switch tables against the US image and guest models."""
import csv
import shlex
import struct
import subprocess
import tempfile
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_selector_status_1509c7c8_oracle as selector
from tools.tests import game_camera_query_1509759c_guest as camera


C = ROOT / 'conker'
UNITS = [('C98F0', 0x1509C7C8, 77, 'jtbl_8009E440', 0x18, 6),
         ('C3E20', 0x1509759C, 127, 'jtbl_8009DED0_game', 0x68, 5)]


def verify(private=None):
    with tempfile.TemporaryDirectory(dir=C/'build', prefix='query-') as scratch:
        check_objects(private, Path(scratch))


def check_objects(private, scratch):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        guards = {row['function'] for row in csv.DictReader(ledger)}
    for unit, entry, count, base, offset, size in UNITS:
        obj = private/f'generated_{unit}.o' if private else C/f'build/src/game/generated_{unit}.c.o'
        name = f'func_{entry:08X}'
        address = int(base[5:13], 16)
        assert name not in guards and syms[name] == entry and syms[base] == address
        data, refs = payload(obj, name)
        assert len(data) == 4*count
        start = elf_slot_offset(elf, entry, len(data))
        off = entry - 0x15000000 + 0x2D4B0
        words = bound_blob(data, refs, syms, elf_order=True)
        assert struct.pack(f'>{count}I', *words) == elf[start:start+len(data)] == rom[off:off+len(data)]
        table = address + offset
        pos = elf_slot_offset(elf, table, size*4)
        literals = elf[pos:pos+size*4]
        orig = table - 0x7FE5B540
        assert literals == rom[orig:orig+size*4]
        raw = Path(str(obj)+'.compact')
        if not private:
            # Make discards the compact object. Replay only the IDO compile,
            # keeping the output path relative because IDO splits on spaces.
            target = obj.relative_to(C).as_posix()
            dry = subprocess.check_output(['make', '-nB', target], cwd=C, text=True)
            command, = [shlex.split(line) for line in dry.splitlines()
                        if line.startswith('../ido/') and target+'.compact' in line]
            raw = scratch/raw.name
            out = command.index('-o') + 1
            assert command[out] == target+'.compact'
            command[out] = raw.relative_to(C).as_posix()
            subprocess.run(command, cwd=C, check=True)
        from tools.pad_generated_object import parse_object
        start = parse_object(raw)[1][name]['value']
        body, original = payload(raw, name)
        translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                      for i, rows in original.items()}
        assert body == data and list(translated.items()) == list(refs.items())
        pool = sections(raw)
        rel = list(struct.iter_unpack('>II', pool['.rel.rodata'][1]))
        assert rel == [(i, 0x102) for i in range(0, offset+size*4, 4)]
        # Only the scene handler has an inserted load. Camera command
        # destinations must match the compiler table without adjustment.
        if unit == 'C3E20':
            assert 'func_15096D78' not in guards
        previous = 0x1509C440 if unit == 'C98F0' else 0x15096D78
        prior = parse_object(raw)[1][f'func_{previous:08X}']
        before = elf_slot_offset(elf, address, offset)
        assert elf[before:before+offset] == rom[orig-offset:orig]
        for i in range(0, offset, 4):
            dest = struct.unpack_from('>I', pool['.rodata'][1], i)[0] - prior['value']
            assert dest % 4 == 0 and 0 <= dest < prior['size']
            if unit == 'C98F0' and dest > 0x2F4:
                dest += 4
            assert previous + dest == struct.unpack_from('>I', elf, before+i)[0]
        for i in range(0, size*4, 4):
            dest = struct.unpack_from('>I', pool['.rodata'][1], offset+i)[0] - start
            assert dest % 4 == 0 and 0 <= dest < len(data)
            assert entry + dest == struct.unpack_from('>I', literals, i)[0]
        pairs = [i for i, rows in refs.items() if rows[0][1] == base]
        assert len(pairs) == 2
        assert int.from_bytes(data[pairs[1]+2:pairs[1]+4], 'big') == offset
        for address in range(0x80408000-offset-4, 0x80408004, 4):
            moved = bound_blob(data, refs, {**syms, base: address}, elf_order=True)
            for hi, lo in zip(pairs[::2], pairs[1::2]):
                assert refs[hi] == [('R_MIPS_HI16', base)] and refs[lo] == [('R_MIPS_LO16', base)]
                actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
                assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
        print(name, 'and switch bindings verified')
        seen = set()
        if entry == selector.ENTRY:
            for number, c in enumerate(selector.cases(), 1):
                initial = selector.fixture(c)
                expected = selector.reference(initial, c)
                m = selector.Oracle(words, initial, c).run()
                assert (m.memory, m.r[2], m.reads) == expected
                seen.update(m.visits)
        else:
            for number, c in enumerate(camera.corpus(), 1):
                initial = camera.fixture(c)
                expected = camera.reference(initial, c)
                m = camera.Machine(words, c, dict(initial), False).run()
                assert (camera.public(m.memory), m.calls, m.r[2]) == expected
                seen.update(m.visits)
        assert set(range(entry, entry+len(data), 4)) <= seen
        print(number, 'guest cases')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
