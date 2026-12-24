"""Verify the current packed record updater without the Note 1394 word guards."""
import csv
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_packed_record_updater as spec
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.check_game_data_layout import audit_layout
from tools.pad_generated_object import parse_object
from tools.tests.test_game_packed_record_updater import PackedRecordUpdaterTests
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'


def native(tmp, function):
    fixture = r'''
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef void struct102;
#define NULL ((void *)0)
static s32 D_800BE9E4, result;
static u8 *record, *binding;
static int calls, removed, error, timer;
static s32 callback(u8 *p) {
    calls++;
    if (p!=record || p[36]!=timer) error=1;
    *(u8 **)(p+48)=binding;
    *(s16 *)(p+16)=-32768;
    *(s16 *)(p+24)=-123;
    p[37]=255;
    D_800BE9E4=0x7FFFFFFF;
    return result;
}
static s32 (*D_8008CBA0[9])(u8 *);
static void func_1516972C(struct102 *p) {
    removed++;
    if (p!=record || (binding && *(s16 *)(binding+4))) error=1;
}
'''
    harness = r'''
static int run(void) {
    static u8 storage[64] __attribute__((aligned(16)));
    static s16 owner[4];
    record=storage;
    for (int i=0; i<256; i++)
    for (int index=0; index<9; index++)
    for (result=-1; result<=2; result++)
    for (int bound=0; bound<2; bound++) {
        calls=removed=error=0;
        binding=bound ? (u8 *)owner : NULL;
        owner[2]=17;
        owner[3]=99;
        D_8008CBA0[index]=callback;
        D_800BE9E4=7;
        timer=i>7 ? i-7 : 0;
        record[35]=index;
        record[36]=i;
        *(u8 **)(record+48)=NULL;
        func_1516D678(record);
        D_8008CBA0[index]=NULL;
        if (error || calls!=1 || removed!=(result==1)) return 1;
        if (owner[2]!=(bound && result==1 ? 0 : 17) || owner[3]!=99) return 2;
        u32 expected=0xFF8000FFu;
        if (result!=1) expected+=(u32)-123*0x7FFFFFFFu;
        if (*(s16 *)(record+16)!=(s16)(expected>>8) || record[37]!=(u8)expected) return 3;
    }
    return 0;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'update.c', tmp / 'update'
    for opt, text, expected in [('-O0', function, 0), ('-O2', function, 0), ('-O3', function, 0),
                                ('-O2', function.replace('== 1', '!= 0'), 1),
                                ('-O2', function.replace('value & 0xFF', '0'), 3)]:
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
    assert size == 192
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    assert relocs == spec.RELOCATIONS
    raw = list(bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, spec.ENTRY, size)
    linked = list(struct.unpack_from('>48I', elf, offset))
    truth = list(struct.unpack_from('>48I', rom, spec.ROM))
    assert raw == linked == truth
    layout = audit_layout(GAME / 'build/conker.us.elf', GAME)
    assert layout['exact'] and layout['bytes'] == 189088
    pointer = struct.pack('>I', spec.ENTRY)
    assert [i for i in range(0x2275E0, 0x2275E0 + layout['bytes'], 4)
            if rom[i:i+4] == pointer] == [0x230310, 0x231454]
    # Reuse the behavioral checks with the current object, bypassing the
    # historical setUpClass that reconstructs the original guarded candidate.
    case = PackedRecordUpdaterTests()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.raw, case.words, case.truth = raw, linked, truth
    (tmp / 'before-elf').write_bytes(elf)
    case.test_02_word_wrap_callbacks_live_state_aliases_and_raw_semantics()
    case.test_03_all_fired_guest_access_fault_prefixes()
    case.test_07_actual_constructor_then_updater_and_installed_cleanup()
    for report in ('semantics', 'prefixes', 'chain'):
        print(report, json.loads((tmp / (report+'.json')).read_text()))
    native(tmp, body(source, spec.FUNCTION))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
