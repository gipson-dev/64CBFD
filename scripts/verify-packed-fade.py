"""Verify the current packed fade callback without the Note 1395 word guards."""
import csv
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_packed_record_scale as spec
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.check_game_data_layout import audit_layout
from tools.pad_generated_object import parse_object
from tools.tests.test_game_packed_record_scale import PackedRecordScaleTests
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'


def native(tmp, function):
    fixture = r'''
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
static s32 D_800BE9E4;
'''
    harness = r'''
static int run(void) {
    static u8 r[48] __attribute__((aligned(16)));
    const u32 steps[] = {0, 1, 2, 255, 256, 0x7fffffff, 0x80000000, 0xffffffff};
    for (u32 i=0; i<256; i++)
    for (u32 speed=0; speed<256; speed++)
    for (u32 timer=0; timer<2; timer++)
    for (unsigned j=0; j<sizeof(steps)/sizeof(*steps); j++) {
        u32 step=steps[j];
        D_800BE9E4=(s32)step;
        r[31]=i;
        r[36]=timer;
        r[38]=speed;
        r[44]=speed;
        r[45]=255-i;
        *(s16 *)(r+20)=123;
        *(s16 *)(r+22)=456;
        u32 value=i;
        if (timer && i!=255) {
            value+=step*128;
            if (!(value>>31) && value>255) value=255;
        } else if (!timer && i) {
            value-=speed*step;
            if (value>>31) value=0;
        }
        int done=!timer && !value;
        s16 extent=(s16)(((speed*256+255-i)*value)>>7);
        if (func_1516ECAC(r)!=done) return 1;
        if (r[31]!=(u8)value || r[36]!=timer || r[38]!=speed) return 2;
        if (*(s16 *)(r+20)!=(done ? 123 : extent)) return 3;
        if (*(s16 *)(r+22)!=(done ? 456 : extent)) return 4;
    }
    return 0;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'update.c', tmp / 'update'
    for opt, text, expected in [('-O0', function, 0), ('-O2', function, 0), ('-O3', function, 0),
                                ('-O2', function.replace('value -=', 'value +='), 1),
                                ('-O2', function.replace('scale >>= 7', 'scale >>= 8'), 3)]:
        path.write_text(fixture + text + '\n' + harness)
        subprocess.run(native_command(opt)+['-fno-strict-aliasing', path, '-o', exe], cwd=ROOT, check=True)
        result = subprocess.run([exe]).returncode
        assert result == expected, (opt, result, expected)
    print('Three native profiles and two negative controls passed')


def verify(tmp):
    source = (GAME / 'src/game/generated_19A8B0.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == spec.FUNCTION for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    i, size = symbols[spec.FUNCTION]['value'], symbols[spec.FUNCTION]['size']
    assert size == 188
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    expected = dict(spec.RELOCATIONS)
    expected[76] = expected.pop(80)  # The second LO16 now precedes the byte load.
    assert relocs == expected
    raw = list(bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, spec.ENTRY, size)
    linked = list(struct.unpack_from('>47I', elf, offset))
    truth = list(struct.unpack_from('>47I', rom, spec.ROM))
    assert raw == linked == truth
    layout = audit_layout(GAME / 'build/conker.us.elf', GAME)
    assert layout['exact'] and layout['bytes'] == 189088
    pointer = struct.pack('>I', spec.ENTRY)
    assert [i for i in range(0x2275E0, 0x2275E0 + layout['bytes'], 4)
            if rom[i:i+4] == pointer] == [0x231664]
    # Reuse the behavioral checks with the current object, bypassing the
    # historical setUpClass that reconstructs the original guarded candidate.
    case = PackedRecordScaleTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.raw, case.words, case.truth = raw, linked, truth
    (tmp / 'before-elf').write_bytes(elf)
    # Use the historical checks for their assertions only. Their receipts
    # describe the old guarded object, so report only measured case counts.
    case.test_02_all_intensity_bytes_word_boundaries_and_record_aliases()
    case.test_03_all_fired_retail_guest_access_prefixes()
    case.test_07_actual_updater_dispatch_then_real_callback_and_cleanup()
    for report, fields in [('semantics', ['cases']), ('prefixes', ['paired_fired_access_faults']),
                           ('connected', ['removed', 'active'])]:
        data = json.loads((tmp / (report+'.json')).read_text())
        print(report, {key: data[key] for key in fields})
    native(tmp, body(source, spec.FUNCTION))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
