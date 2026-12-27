"""Compare random effect routing with the US image at both real thresholds."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.check_game_data_layout import audit_layout
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.pad_generated_object import parse_object
from tools.tests.test_game_random_effect_router_private import GameRandomEffectRouterPrivateTests, match
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'


def native(tmp, function, thresholds):
    fixture = r'''
typedef unsigned char u8;
typedef int s32;
typedef float f32;
typedef union { unsigned bits; f32 f; } Single;
static f32 D_800A9D84, D_800A9D88, first, second;
static u8 actor[16];
static int draws, route, flag, channel, error;
static f32 func_150ADA68(void) {
    /* Make an early actor-byte read observable. */
    if (++draws==2) actor[12]^=255;
    return draws==1 ? first : second;
}
static void capture(f32 *p, int kind, int mode, int id) {
    if (route || p[0]!=1.25f || p[1]!=-2.5f || p[2]!=3.75f) error=1;
    route=kind;
    flag=mode;
    channel=id;
}
static void func_151AEAB4(f32 *p, s32 mode, s32 id) {
    capture(p,1,mode,id);
}
static void *func_151AE984(void *p, f32 x, f32 y, f32 z, u8 mode, u8 id) {
    if (x!=-10.0f || y!=11.0f || z!=12.0f) error=1;
    capture(p,2,mode,id);
    return p;
}
'''
    harness = r'''
static int run(void) {
    const unsigned a=GATE_BITS, b=FLAG_BITS;
    unsigned samples[]={a-1,a,a+1,0x3e7fffff,0x3e800000,0x3e800001,0x7fc12345};
    unsigned flags[]={0xbf800000,0x80000000,0,0x3f800000,b-1,b,b+1,0x7fc54321};
    D_800A9D84=(Single){a}.f;
    D_800A9D88=(Single){b}.f;
    for (int i=0; i<7; i++)
    for (int j=0; j<8; j++)
    for (int k=0; k<256; k++) {
        first=(Single){samples[i]}.f;
        second=(Single){flags[j]}.f;
        actor[12]=k;
        draws=route=error=0;
        func_151AE890(1.25f,-2.5f,3.75f,-10.0f,11.0f,12.0f,actor);
        int expected=i==0 ? 0 : i<4 ? 1 : 2;
        if (error || route!=expected || draws!=(expected ? 2 : 1)) return 1;
        if (route && channel!=(k^255)) return 2;
        if (route && flag!=(route==1 ? (j>=3 && j<=6) : (j==3 || j==6))) return 3;
    }
    return 0;
}
'''.replace('GATE_BITS', hex(thresholds[0])).replace('FLAG_BITS', hex(thresholds[1]))
    harness += START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'router.c', tmp / 'router'
    for opt, text, expected in [('-O0', function, 0), ('-O2', function, 0), ('-O3', function, 0),
                                ('-O2', function.replace('< 0.25f', '<= 0.25f'), 1),
                                ('-O2', function.replace('0.0f < ', '0.0f <= '), 3)]:
        path.write_text(fixture + text + '\n' + harness)
        subprocess.run(native_command(opt)+[path, '-o', exe], cwd=ROOT, check=True)
        result = subprocess.run([exe]).returncode
        assert result == expected, (opt, result, expected)
    print('Three native profiles and two negative controls passed')


def verify_trail(tmp, source, text, symbols, refs, rom, elf):
    """Check the raw trail emitter independently of the production padder."""
    from unittest.mock import patch
    from tools.experiments import game_random_trail_151aeab4_recovery as trail
    # Use the current ELF for service addresses instead of the adoption archive.
    with patch.object(trail, 'FROZEN', ROOT):
        from tools.tests import game_random_trail_151aeab4_oracle as oracle
        from tools.tests import game_random_trail_151aeab4_native as harness
        from tools.tests import game_random_trail_151aeab4_normalization as normalization
        from tools.tests import game_random_trail_151aeab4_proof as proof

    start = symbols[trail.NAME]['value']
    assert symbols[trail.NAME]['size'] == 480
    relocs = {i-start: v for i, v in refs.items() if start <= i < start+480}
    raw = list(bound_blob(text[start:start+480], relocs))
    original = trail.PIN['bound_source_words']
    assert len(raw) == len(original) == 120
    changed = [i for i in range(120) if raw[i] != original[i]]
    assert len(changed) == 26
    for i in changed:
        assert raw[i] == original[i]-4 and raw[i] >> 21 & 31 == 29
        assert 0x5C <= raw[i] & 0xFFFF < 0x94

    truth = list(struct.unpack_from('>123I', rom, trail.ROM))
    offset = elf_slot_offset(elf, trail.ENTRY, 492)
    assert list(struct.unpack_from('>123I', elf, offset)) == truth
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == trail.NAME]
    insertions = [int(r['offset'], 16)//4 for r in rows if r['insert_after']]
    assert insertions == [18, 26, 52]
    differences = [i for i, word in enumerate(raw)
                   if word != truth[i+sum(j < i for j in insertions)]]
    assert len(differences) == 33
    assert differences == [int(r['offset'], 16)//4 for r in rows]

    normalized = normalization.derive(original)
    proof.prove(truth, normalized)
    for case in oracle.cases():
        oracle.verify(raw, case)
    with patch.object(harness, 'p', tmp), patch.dict(trail.PIN, body=body(source, trail.NAME)):
        harness.main()
    print('Randomized trail stack layout, guest and native checks passed')


def verify(tmp):
    source = (GAME / 'src/game/generated_1D92F0.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == match.FUNCTION for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    verify_trail(tmp, source, text, symbols, refs, rom, elf)
    i, size = symbols[match.FUNCTION]['value'], symbols[match.FUNCTION]['size']
    assert size == 244
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    assert len(relocs) == 9
    raw = list(bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, match.ENTRY, size)
    truth = list(struct.unpack_from('>61I', rom, match.ROM))
    assert raw == list(struct.unpack_from('>61I', elf, offset)) == truth
    layout = audit_layout(GAME / 'build/conker.us.elf', GAME)
    assert layout['exact'] and layout['bytes'] == 189088
    assert struct.unpack_from('>I', rom, 0x22E548)[0] == match.ENTRY
    data = 0x2275E0 + 0x800A9D84 - 0x80082B20
    a, b = struct.unpack_from('>II', rom, data)
    gate, flag_gate = struct.unpack_from('>ff', rom, data)
    assert 0 < gate < 0.25 < flag_gate < 1
    case = GameRandomEffectRouterPrivateTests()
    case.retail, case.candidate = truth, raw
    case.test_01_all_routes_threshold_edges_flags_and_payload_bits()
    for first, second, channel in itertools.product(
            (a-1, a, a+1, 0x3E7FFFFF, 0x3E800000, 0x3E800001, 0x7FC12345),
            (0xBF800000, 0x80000000, 0, 0x3F800000, b-1, b, b+1, 0x7FC54321),
            (0, 127, 128, 255)):
        case.compare(first, second, gate, flag_gate, actor_byte=channel)
    print('240 synthetic and 224 retail-threshold guest cases passed')
    native(tmp, body(source, match.FUNCTION), (a, b))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
