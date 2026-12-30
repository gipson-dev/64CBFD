"""Check the IDO point-list register assignment and replay the original behavior tests."""
import csv
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.pad_generated_object import parse_object
from tools.tests import test_game_point_list_transform_audit as audit


def schedule(words):
    # The incoming descriptor and input share s1. Exchange count and output
    # (s2/s0) only during their live ranges, keeping ABI save slots intact.
    result = list(words)
    for i, fields in {5: (11,), 17: (16,), 32: (21,), 35: (21,),
                      46: (21, 16), 48: (21,), 49: (21, 16)}.items():
        for shift in fields:
            assert (words[i] >> shift) & 31 in (16, 18)
            result[i] ^= 2 << shift
    result[2], result[3], result[8] = words[3], words[8], words[2]
    result[4], result[5] = result[5], result[4]
    return result


def verify(source, ledger):
    root = Path.cwd()
    text = source.read_text()
    start = text.index('void func_15145CD0(')
    case = audit.GamePointListTransformAuditTests()
    case.BODY = text[start:text.index('\n}', start) + 2]
    rom = (root / 'conker/conker.us.bin').read_bytes()
    case.retail = list(struct.unpack_from('>57I', rom, audit.screen.ROM))
    case.connected = dict(zip(range(audit.TRANSFORM, audit.TRANSFORM + 160, 4),
                              struct.unpack_from('>40I', rom, 0xD4E10)))
    receipts = {}
    case.receipt = lambda key, value: receipts.update({key: value['cases']})
    with tempfile.TemporaryDirectory(dir=root / 'conker/build') as tmp:
        case.path = Path(tmp)
        obj = case.path / 'owner.o'
        flags = ('../ido/ido5.3_recomp/cc -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed '
                 '-nostdinc -non_shared -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM '
                 '-DF3DEX_GBI_2 -D_MIPS_SZLONG=32 -woff 649,838 -I . -I include '
                 '-I include/2.0L -I include/2.0L/PR -I include/libc -I src/libultra/os '
                 '-I src/libultra/audio -I src/libultra/io -I src -O2 -g3 -mips2 -o32 -o')
        subprocess.run([*flags.split(), obj.relative_to(root / 'conker'), source.relative_to('conker')],
                       cwd='conker', check=True)
        code, symbols, rel = parse_object(obj)
        symbol = symbols[audit.screen.FUNCTION]
        base = symbol['value']
        assert symbol['size'] == 228
        case.words = list(struct.unpack_from('>57I', code, base))
        assert case.words[0] == 0x27BDFF78
        calls = {i-base: v for i, v in rel.items() if base <= i < base+228}
        assert calls == {56: [('R_MIPS_26', 'func_150A8050')], 176: [('R_MIPS_26', 'func_150A7960')]}
        for offset, ((_, name),) in calls.items():
            assert case.words[offset//4] == 0x0C000000
            case.words[offset//4] |= (audit.screen.SYMBOLS[name] >> 2) & 0x03FFFFFF
        assert sum(x != y for x, y in zip(case.words, case.retail)) == 11
        assert schedule(case.words) == case.retail
        with ledger.open(newline='') as stream:
            rows = [row for row in csv.DictReader(stream) if row['function'] == audit.screen.FUNCTION]
        assert all(row['filename'] == 'game_16EE20' and row['omit'] == 'false'
                   and not row['insert_after'] and not row['insert_after_relocations']
                   and row['expected_relocations'] == row['replacement_relocations'] == '-'
                   for row in rows)
        assert [(int(row['offset'], 0), int(row['expected'], 0), int(row['replacement'], 0))
                for row in rows] == [(4*i, x, y) for i, (x, y) in enumerate(zip(case.words, case.retail)) if x != y]
        case.test_signed_count_post_provider_reads_and_sequential_point_aliases()
        case.test_connected_original_point_helper_and_nonpositive_count_without_lists()
        case.test_required_descriptor_lists_points_and_outputs_fail_closed()
        case.test_actual_32bit_c_every_translation_halfword_and_callback_mutation()
    print('transformPointList', receipts)


if __name__ == '__main__':
    verify(Path('conker/src/game_16EE20.c'), Path('conker/retail_word_patches.us.csv'))
