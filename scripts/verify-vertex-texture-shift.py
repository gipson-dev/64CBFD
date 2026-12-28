"""Check packed texture shifts, live buffer selection and vertex store order."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_vertex_texcoord_shift_match as model

UNIT = 'src/game/generated_142560.c'
NAME = 'func_15116058'
ENTRY = 0x15116058


def compile_slot(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '-O2' in cmd and '--function-object '+NAME+'=' not in plan
    subprocess.run(cmd[:-2]+[tmp/'raw.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp/'raw.o', NAME)
    fitted, bindings = payload(GAME/target, NAME)
    assert len(raw) == len(fitted) == 184 and refs == bindings
    assert refs == {36: [('R_MIPS_HI16', 'D_800BE9C0')], 40: [('R_MIPS_LO16', 'D_800BE9C0')]}
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == NAME]
    assert [int(row['offset'], 0)//4 for row in rows] == [0, 2, 3, 4, 5, 6, 8]
    checked = bytearray(raw)
    for row in rows:
        at = int(row['offset'], 0)
        assert struct.unpack_from('>I', raw, at)[0] == int(row['expected'], 0)
        struct.pack_into('>I', checked, at, int(row['replacement'], 0))
    assert checked == fitted
    return [list(bound_blob(code, refs, elf_order=True)) for code in (raw, fitted)]


def controls(body):
    changes = {
        'wrong_high_shift': ('>> 16', '>> 15'),
        'wrong_low': ('packedOffset & 0xFFFF;', 'packedOffset >> 16;'),
        'wrong_second_source': ('!D_800BE9C0] + index * 16 + 10', '!D_800BE9C0] + index * 16 + 8'),
        'wrong_destination': ('buffers[D_800BE9C0]', 'buffers[!D_800BE9C0]'),
        'subtract_s': ('+ offsetS;', '- offsetS;'),
        'subtract_t': ('+ offsetT;', '- offsetT;'),
        'wrong_stride': ('index * 16', 'index * 8'),
        'byte_store': ('*(s16 *)(record->buffers[D_800BE9C0]', '*(s8 *)(record->buffers[D_800BE9C0]'),
    }
    variants = {key: body.replace(*change) for key, change in changes.items()}
    assert body not in variants.values()
    return variants


def verify(tmp):
    case = model.VertexTexcoordShiftTests()
    case.receipt, case.fresh = {}, tmp
    case.raw, case.words = compile_slot(tmp)
    rom = (GAME/'conker.us.bin').read_bytes()
    elf = (GAME/'build/conker.us.elf').read_bytes()
    at = elf_slot_offset(elf, ENTRY, 184)
    assert elf[at:at+184] == rom[0x143508:0x1435C0]
    case.truth = list(struct.unpack_from('>46I', rom, 0x143508))
    assert case.truth == case.words
    for prefix in (0x08000000, 0x0C000000, None):
        value = ENTRY if prefix is None else prefix | ((ENTRY >> 2) & 0x3FFFFFF)
        assert struct.pack('>I', value) not in rom
    case.test_02_raw_and_normalized_boundaries_and_buffer_bytes()
    case.test_03_live_count_selector_pointer_and_packed_aliases()
    case.test_05_faults_sparse_empty_and_large_unsigned_count_prefix()
    source = (GAME/UNIT).read_text()
    i = source.index('void '+NAME+'(')
    body = source[i:source.index('\n}', i)+2]
    with patch.object(model.source, 'SELECTED', body), patch.object(model, 'controls', return_value=controls(body)):
        case.test_04_native32_actual_C_and_effective_controls()
    print(case.receipt)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
