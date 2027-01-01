"""Check the per-view actor visibility schedule against the US Game image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, mips_const as mips
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = 'src/game/generated_58F80.c'
NAME = 'func_1502E4C4'
ENTRY = 0x1502E4C4


def schedule(code, refs):
    words = list(struct.unpack('>334I', code))
    order = list(range(334))
    # IDO preloads the stack limit. Retail reads it only on the zero path.
    # Both nonzero paths construct 100000 and jump to word 169.
    assert words[159:164] == [0x02A02825, 0xC7AA0074, 0x912A0197, 0x3C010000, 0x8FB0005C]
    assert words[164:169] == [0x11400004, 0x02982021, 0x3C100001, 0x10000001, 0x361086A0]
    order[152:169] = [*range(153, 159), 152, 159, 161, 160, 162, *range(164, 169), 163]
    # Exchange the operands of the player-record address addition.
    assert words[157] == 0x02D94021
    words[157] = 0x03364021
    words[167] += 1

    # Move the fourth argument before jal. The saved mode then fills its delay slot.
    assert words[239:242] == [0x0C000000, 0x00003825, 0x2410FFFF]
    order[239:241] = [240, 239]
    order[282:288] = [285, 282, 283, 284, 287, 286]
    assert sorted(order) == list(range(334))
    moved = {4*i: refs[4*j] for i, j in enumerate(order) if 4*j in refs}
    return struct.pack('>334I', *(words[j] for j in order)), moved


def check_view_inputs(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x100000)
    cpu.mem_write(ENTRY, code)
    stack, player, camera, owner = 0x110000, 0x120000, 0x130000, 0x140000

    def store(address, value):
        cpu.mem_write(address, struct.pack('>I', value))

    # Observe the join directly, including fallthrough from the default load.
    join = ENTRY + 169 * 4
    cpu.hook_add(UC_HOOK_CODE, lambda uc, pc, size, data: uc.emu_stop(), begin=join, end=join)
    store(0xDBFF0, player)
    store(0xBE628, camera)
    for view in range(4):
        store(player + view * 0x9A0 + 0x3D4, owner)
        for flag in (0, 1, 255):
            cpu.mem_write(owner + 0x197, bytes([flag]))
            for limit in (0, 20, 65535):
                store(stack + 0x5C, limit)
                matrix = 0x800D9C10 + view * 64
                for reg, value in [(mips.UC_MIPS_REG_SP, stack), (mips.UC_MIPS_REG_S4, view * 384),
                                   (mips.UC_MIPS_REG_S5, matrix), (mips.UC_MIPS_REG_S6, view * 0x9A0),
                                   (mips.UC_MIPS_REG_S0, -1), (mips.UC_MIPS_REG_S3, -1)]:
                    cpu.reg_write(reg, value)
                cpu.emu_start(ENTRY + 151 * 4, ENTRY + 180 * 4, count=24)
                assert cpu.reg_read(mips.UC_MIPS_REG_PC) == ENTRY + 169 * 4
                assert cpu.reg_read(mips.UC_MIPS_REG_S0) == (100000 if flag else limit)
                assert cpu.reg_read(mips.UC_MIPS_REG_S3) == 0
                assert cpu.reg_read(mips.UC_MIPS_REG_A0) == camera + view * 384
                assert cpu.reg_read(mips.UC_MIPS_REG_A1) == matrix


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cc = next(shlex.split(line) for line in plan.splitlines()
              if '/cc -c ' in line and ' -o ' + obj + '.compact ' in line)
    subprocess.run(cc[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    code, refs = payload(tmp / 'raw.o', NAME)
    fitted, reloc = payload(GAME / obj, NAME)
    assert len(refs) == len(reloc) == 40
    assert schedule(code, refs) == (fitted, reloc)
    differences = [i for i in range(0, len(code), 4)
                   if (code[i:i+4], refs.get(i)) != (fitted[i:i+4], reloc.get(i))]
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        offsets = [int(row['offset'], 0) for row in csv.DictReader(stream)
                   if row['function'] == NAME]
    assert len(offsets) == 23 and differences == offsets
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    linked = struct.pack('>334I', *bound_blob(fitted, reloc, symbols, elf_order=True))
    at = elf_slot_offset(elf, ENTRY, len(code))
    assert linked == elf[at:at+len(code)] == rom[0x5B974:0x5B974+len(code)]
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    assert [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal] == [0x592B0]
    call = elf_slot_offset(elf, 0x1502BE00, 8)
    assert elf[call:call+8] == rom[0x592B0:0x592B8]
    check_view_inputs(struct.pack('>334I', *bound_blob(code, refs, symbols, elf_order=True)))
    check_view_inputs(linked)
    print('36 raw and 36 linked projection setups passed.')
    print('Actor visibility verified 311 direct words, 23 guards, 40 relocations and one caller.')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
