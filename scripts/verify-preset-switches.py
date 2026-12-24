"""Verify the record preset switch tables against the US image and guest models."""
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
from functools import lru_cache
from tools.experiments import game_preset_variant_classifier_1518fdc4_match as classifier
from tools.experiments import game_preset_pointer_selector_1519003c_match as selector

C = ROOT / 'conker'
# Use the installed ELF for the guest fixtures instead of archived builds.
for packet in (classifier, selector):
    packet.B = ROOT
    packet.tables = lru_cache(maxsize=1)(packet.tables)
from tools.tests import game_preset_variant_classifier_1518fdc4_guest as variant
from tools.tests import game_preset_pointer_selector_1519003c_guest as pointer

UNITS = [(0x1518FDC4, 158, 0, variant), (0x1519003C, 120, 580, pointer)]


def verify(private=None):
    with tempfile.TemporaryDirectory(dir=C/'build', prefix='preset-') as scratch:
        check_objects(private, Path(scratch))


def check_objects(private, scratch):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        guards = {row['function'] for row in csv.DictReader(ledger)}
    obj = private/'generated_1BA1D0.o' if private else C/'build/src/game/generated_1BA1D0.c.o'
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
    base = 'jtbl_800A7B7C'
    for entry, count, offset, model in UNITS:
        size = 122 + 23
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
        start = parse_object(raw)[1][name]['value']
        body, original = payload(raw, name)
        translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                      for i, rows in original.items()}
        assert body == data and list(translated.items()) == list(refs.items())
        pool = sections(raw)
        rel = list(struct.iter_unpack('>II', pool['.rel.rodata'][1]))
        assert rel == [(i, 0x102) for i in range(0, 1232, 4)]
        for i in range(0, size*4, 4):
            dest = struct.unpack_from('>I', pool['.rodata'][1], offset+i)[0] - start
            assert dest % 4 == 0 and 0 <= dest < len(data)
            assert entry + dest == struct.unpack_from('>I', literals, i)[0]
        pairs = [i for i, rows in refs.items() if rows[0][1] == base]
        assert len(pairs) == 4
        assert [int.from_bytes(data[i+2:i+4], 'big') for i in pairs[1::2]] == [offset, offset+488]
        for address in range(0x80408000-offset-492, 0x80408004, 4):
            moved = bound_blob(data, refs, {**syms, base: address}, elf_order=True)
            for hi, lo in zip(pairs[::2], pairs[1::2]):
                assert refs[hi] == [('R_MIPS_HI16', base)] and refs[lo] == [('R_MIPS_LO16', base)]
                actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
                assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
        print(name, 'and switch bindings verified')
        seen = set()
        for number, c in enumerate(model.corpus(), 1):
            initial = model.fixture(c)
            wanted, answer = model.reference(initial, c)
            m = model.Oracle(words, c, initial).run()
            assert m.memory == wanted and m.r[2] == answer
            assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:]
            assert m.f == m.before_f and not m.calls
            seen.update(m.visits)
        visited = {(pc-entry)//4 for pc in seen if entry <= pc < entry+len(data)}
        assert visited == model.CFG(words)
        print(number, 'guest cases,', len(visited), 'reachable words')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
