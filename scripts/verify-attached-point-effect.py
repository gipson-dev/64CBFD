"""Check the attached-point particle payload against the linked US image."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_point_effect_payload_match import prove_roles
from tools.tests import game_point_effect_payload_integration as callers
from tools.tests import game_point_effect_payload_native as native
from tools.tests import game_point_effect_payload_oracle as guest

NAME = 'func_15193660'
OWNER = 'src/game/generated_1C0B10.c'


def streams(tmp, rom, elf):
    obj = 'build/' + OWNER + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    assert f'--function-object {NAME}={obj}.paired.compact' in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {obj}.paired.compact ' in line]
    assert '-Wo,-noprecolor' in cmd
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', OWNER], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'owner.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(raw) == len(fitted) == 404 and len(refs) == len(bindings) == 20
    moved = dict(refs)
    moved[168] = moved.pop(176)
    assert moved == bindings and moved[168] == [('R_MIPS_HI16', 'D_800A81E0')]
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = [(int(r['offset'], 0), int(r['expected'], 0), int(r['replacement'], 0))
                  for r in csv.DictReader(stream) if r['function'] == NAME]
    assert [off for off, _, _ in guards] == [4*i for i in (18, 33, 42, 44, 84, 85, 91, 92)]
    assert raw[172:176] == fitted[172:176] == bytes.fromhex("240e0021")
    proof = prove_roles(raw, fitted, refs, bindings, guards)
    assert proof['ordered_observations'] == 63
    retail = rom[0x1C0B10:0x1C0CA4]
    off = guest.elf_slot_offset(elf, guest.ENTRY, 404)
    assert elf[off:off+404] == retail == struct.pack('>101I', *bound_blob(fitted, bindings))

    def programs(output, layout):
        # Exercise both sides of a signed low-half carry with independent ROM fixups.
        delta = layout * 0x1000000
        point, factory = guest.POINT + delta, guest.FACTORY + delta
        base = (0x800A81C0, 0x80117FFC, 0x80228004)[layout]
        symbols = {f'D_800A{0x81C0+i:04X}': base+i for i in range(0, 36, 4)}
        symbols.update(func_15142314=point, func_15152520=factory)
        original = list(struct.unpack('>101I', retail))
        for offset, [(kind, symbol)] in bindings.items():
            i, addr = offset // 4, symbols[symbol]
            if kind == 'R_MIPS_26':
                original[i] = 0x0C000000 | ((addr >> 2) & 0x3FFFFFF)
            else:
                assert kind in ('R_MIPS_HI16', 'R_MIPS_LO16')
                part = (addr + 0x8000) >> 16 if kind == 'R_MIPS_HI16' else addr
                original[i] = (original[i] & 0xffff0000) | (part & 0xffff)
        compiled = list(bound_blob(raw, refs, symbols))
        final = list(bound_blob(fitted, bindings, symbols))
        assert original == final
        entry = guest.ENTRY + delta
        return entry, dict(entry=entry, symbols=symbols, point=point, factory=factory), [original, final, compiled]

    return programs


def connected(rom, elf, programs):
    # The historical fixture expected a stub factory. Both callees now match retail.
    code = {}
    for pc, pos, count in ((guest.POINT, 0x16F7C4, 49), (guest.FACTORY, 0x17F9D0, 213)):
        off = guest.elf_slot_offset(elf, pc, count * 4)
        blob = elf[off:off+count*4]
        assert blob == rom[pos:pos+count*4]
        code.update(zip(range(pc, pc+count*4, 4), struct.unpack(f'>{count}I', blob)))
    entry, layout, words = programs(None, 0)
    seen = set()
    for seed, fixed, mutation, phase in itertools.product(range(4), (0, 1), (0, 1, 2, 3, 4, 8, 12), (0, 8)):
        c = guest.Case(seed=seed, fixed=fixed, mutation=mutation, phase=phase,
                       mode=(0, 255, 0x80000000, 0xFFFFFFFF)[seed], extra=seed)
        initial = guest.fixture(c, layout)
        expected, calls, packets = guest.reference(initial, c, layout)
        expected, calls, spawns = guest.factory_reference(expected, c, layout, calls, packets)
        models = [guest.Oracle(body, initial, c, layout, entry, connected=code).run() for body in words]
        guest.compare(models, c, expected, calls, packets)
        for model in models:
            assert model.spawns == spawns
            seen.update(model.visits)
    traps = {pc for pc, w in code.items() if w & 0xfc00003f == 13}
    assert len(traps) == 4 and set(code) - traps <= seen and not traps & seen
    print('112 connected cases and 258 non-trap helper words passed', flush=True)


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    programs = streams(tmp, rom, elf)
    source = (GAME / OWNER).read_text()
    start = source.index('void func_15193660(')
    body = source[start:source.index('\n}', start)+2]
    report = native.qualify(GAME.parent, tmp, body, source[:start], guest)
    assert report['cases_per_profile'] == 336 and report['effective_controls_each'] == 9
    print('336 native cases and nine controls per profile passed', flush=True)
    connected(rom, elf, programs)
    with patch.object(guest, 'programs', programs):
        links = callers.qualify(GAME.parent, tmp, guest)
        assert links['original_callers'] == 3 and links['total_cases'] == 648
        report = guest.qualify(GAME.parent, tmp)
        assert report['cases'] == 3561 and report['access_prefix_triples'] == 125
        print('648 caller cases, 3561 guest cases and 125 access prefixes passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
