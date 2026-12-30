"""Rebuild the environment color scanner and check its schedule, linked slot and behavior."""
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments import game_environment_color_scan_match as scan
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_environment_color_scan_match import ColorScanTests

GAME = ROOT / 'conker'
NAME = 'func_15012ED8'
SOURCE = 'src/game/generated_3FC60.c'
OWNER = 'build/' + SOURCE + '.o'


def main():
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OWNER + '.compact ' in line]
    assert cmd[-1] == SOURCE
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        obj = Path(folder) / 'colors.o'
        subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
        raw = payload(obj, NAME)
        ledger = (GAME / 'retail_word_patches.us.csv').read_bytes().splitlines()
        rows = scan.scan_rows(ledger[0] + b'\n', *raw).splitlines()
        assert len(rows) == 39
        assert rows == [row for row in ledger if b',func_15012ED8,' in row]
        padded = payload(GAME / OWNER, NAME)
        assert scan.normalized(*raw)[:2] == padded
        elf = (GAME / 'build/conker.us.elf').read_bytes()
        symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
        assert symbols[NAME] == scan.ENTRY
        start = elf_slot_offset(elf, scan.ENTRY, scan.SIZE)
        slot = (GAME / 'conker.us.bin').read_bytes()[scan.ROM:scan.ROM + scan.SIZE]
        assert elf[start:start + scan.SIZE] == slot
        case = ColorScanTests()
        case.out = Path(folder)
        case.truth = list(scan.struct.unpack('>46I', slot))
        case.words = list(bound_blob(*padded, symbols, elf_order=True))
        case.raw = list(bound_blob(*raw, symbols, elf_order=True))
        assert case.words == case.truth
        case.test_02_guest_reference_all_opcodes_slots_aliases_and_word_coverage()
        print(case.receipt['guest'])
        body = (GAME / SOURCE).read_text()
        begin = body.index('s32 ' + NAME + '(u32 *displayList) {')
        case.check_native(body[begin:body.index('\n}', begin) + 2])
        print(case.receipt['native32']['cases_per_optimization'], 'native cases per profile')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    main()
