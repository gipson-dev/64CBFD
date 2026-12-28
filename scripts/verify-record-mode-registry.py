"""Check the record registry's unpatched register allocation against the US slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

OBJ = 'build/src/game/generated_14CE30.c.o'
NAME = 'func_1511F990'
ENTRY = 0x1511F990


def retail_word(i, word):
    # t6..t9 rotate throughout the routine. The inner peer lookup also
    # rotates t0, t3 and t4 until the pointer reload at instruction 145.
    registers = {14: 15, 15: 24, 24: 25, 25: 14}
    if 126 <= i <= 144:
        registers.update({11: 8, 12: 11, 8: 12})
    opcode = word >> 26
    if opcode == 0:
        fields = (21, 16, 11)
    elif opcode == 17:
        fields = (16,) if (word >> 21) & 31 == 4 else ()  # mtc1
    elif opcode in (1, 57):
        fields = (21,)  # bltz, swc1
    else:
        fields = (21, 16)
    for shift in fields:
        reg = (word >> shift) & 31
        word ^= (reg ^ registers.get(reg, reg)) << shift
    if i in (143, 156):
        # Both inputs are zero-extended flag bytes from lbu.
        assert word >> 26 == 12 and word & 0xffff == 0xfc
        word |= 0xff00
    return word


def verify():
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o ' + OBJ + '.compact ' in line]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        obj = Path(tmp) / 'registry.o'
        subprocess.run(cmd[:-2] + [obj, cmd[-1]], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
        reset = 'func_1511F980'
        assert payload(obj, reset) == payload(GAME / OBJ, reset)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert refs == bindings and len(refs) == 12
    before = struct.unpack('>162I', raw)
    after = struct.unpack('>162I', fitted)
    assert [retail_word(i, w) for i, w in enumerate(before)] == list(after)
    with (GAME / 'retail_word_patches.us.csv').open(newline='') as f:
        guards = [r for r in csv.DictReader(f) if r['function'] == NAME]
    offsets = [4*i for i, w in enumerate(before) if w != after[i]]
    assert len(offsets) == 64 and offsets == [int(r['offset'], 0) for r in guards]
    for offset, row in zip(offsets, guards):
        assert int(row['expected'], 0) == before[offset // 4]
        assert int(row['replacement'], 0) == after[offset // 4]
        ref = '|'.join(kind + ':' + name for kind, name in refs.get(offset, [])) or '-'
        assert row['expected_relocations'] == row['replacement_relocations'] == ref
        assert not row['insert_after'] and row['omit'] == 'false'
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    syms = {name: info[1] for _, name, info, _ in symbol_rows(elf) if name}
    at = elf_slot_offset(elf, ENTRY, len(raw))
    with (GAME / 'conker.us.bin').open('rb') as rom:
        rom.seek(ENTRY - 0x15000000 + 0x2D4B0)
        truth = rom.read(len(raw))
    assert syms[NAME] == ENTRY and elf[at:at+len(raw)] == truth
    assert list(bound_blob(fitted, refs, syms)) == list(struct.unpack('>162I', truth))
    print('Record registry verified: 162 words, 12 bindings, 64 guards')


if __name__ == '__main__':
    verify()
