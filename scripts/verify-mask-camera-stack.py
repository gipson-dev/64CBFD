"""Check the unpatched record teardown and camera transition routines."""
import csv
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests import test_game_record_mask_teardown_match as mask
from tools.tests import test_game_camera_entry as camera
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'


def verify_mask(tmp, rom, source, raw, retail):
    class Current(mask.GameRecordMaskTeardownMatchTests):
        @property
        def padded(self):
            offset = mask.elf_slot_offset(self.before, mask.screen.ENTRY, 356)
            return list(struct.unpack_from('>89I', self.before, offset))

    test = Current()
    test.root, test.out, test.rom = ROOT, tmp, rom
    test.before = (GAME / 'build/conker.us.elf').read_bytes()
    test.raw, test.retail = raw, retail
    assert test.padded == raw
    helper = struct.unpack_from('>27I', rom, 0x6B6A4)
    test.connected = {mask.HELPER+i*4: w for i, w in enumerate(helper)}
    test.test_02_state_domain_pointer_count_mask_and_bit_boundaries()
    test.test_03_callback_live_reads_cached_inputs_and_public_aliases()
    test.test_10_actual_retail_caller85_and_linked_mask_query30_chain()
    for file in sorted(tmp.glob('*.json')):
        print(file.stem, json.loads(file.read_text())['cases'], flush=True)
    selected = body(source, 'func_1503E260')
    for opt in ('-O0', '-O2', '-O3'):
        assert test.run_native('mask'+opt, mask.NATIVE+selected+mask.NATIVE_MAIN, opt) == (0, '')
    bad = selected.replace('bits[index] != 255', 'bits[index] != 31')
    assert test.run_native('bad-mask', mask.NATIVE+bad+mask.NATIVE_MAIN)[0] != 0


def verify_camera(tmp, source):
    camera.CameraEntryTests().test_camera_entry()
    print(len(list(camera.cases())), 'camera guest cases', flush=True)
    src = tmp / 'camera.c'
    src.write_text(source[:source.index('void func_1511FC60(')] +
                   body(source, 'func_1511FC60') + r"""
static union {struct108 camera; u8 bytes[0x1000];} storage;
static struct127 actor, link;
static int calls, bad, kind;
u8 D_800D1940;
f32 D_800A3380=0.5f, D_800A3384=2.0f, D_800A3388=3.0f;
void func_151C9BA0(struct108 *c,s32 k) {
    if(c!=&storage.camera || k!=kind || calls) bad=1;
    c->unk23E=10;
    calls=1;
}
void func_151216F8(u8 *c) {
    if(c!=storage.bytes || calls>1) bad=1;
    calls+=2;
}
void func_15048758(f32 *p) {
    if(p!=&((CameraEntry *)(storage.bytes+0x740))->targetYaw || calls<2) bad=1;
    calls+=4;
}
f32 sqrtf(f32 v) { if(v!=25.0f) bad=1; return 5.0f; }
static int run(void) {
    struct108 *c=&storage.camera;
    CameraEntry *s=(CameraEntry *)(storage.bytes+0x740);
    for(kind=0;kind<256;kind++) for(int flags=0;flags<8;flags++) {
        for(unsigned i=0;i<sizeof(storage);i++) storage.bytes[i]=0;
        calls=0;
        c->unk23E=kind; c->unk3D0=&actor; c->unk3D4=&link;
        c->unk2BC=3; c->unk2C4=4; c->unk374=90;
        storage.bytes[0x92C]=flags&1;
        *(f32 *)(storage.bytes+0x370)=flags&2 ? 120.0f : 100.0f;
        s->override=flags&4; s->pitchOverride=17.0f;
        func_1511FC60(c);
        int special=kind==9 || (kind>=55 && kind<=59) || kind==21 || kind==38;
        int fixed=kind==10 || kind==2 || kind==18 || kind==3 || kind==52;
        if(bad || calls!=6+special || storage.bytes[0x84C]!=special) return 1;
        if(s->distance!=(flags&1 ? 5 : 90) || c->unk374!=110 || s->targetDistance!=110) return 2;
        if(s->limit!=(fixed ? 90 : (flags&2 ? 220 : 330))) return 3;
        if(s->direction!=((fixed || (flags&2)) ? -1 : 1)) return 4;
        if(s->pitch!=(flags&4 ? 17 : (kind==15 ? 27 : 0))) return 5;
        if(c->unk348!=((special || kind==0 || kind==12) ? 60 : 30)) return 6;
    }
    return 0;
}
""" + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'camera'
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', '-fno-builtin', src, '-o', exe],
                       cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, 'camera and mask native checks passed')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {r['function'] for r in csv.DictReader(stream)}
    for unit, entry, count, sites in [('6B320', 0x1503E260, 89, [0x6C7A8, 0x8E460]),
                                      ('14D110', 0x1511FC60, 318, [0x150868])]:
        name = f'func_{entry:08X}'
        source = (GAME / ('src/game/generated_'+unit+'.c')).read_text()
        obj, _ = compile_owner(ROOT, tmp, source, 'check'+unit)
        text, symbols, refs = parse_object(obj)
        assert name not in guards and symbols[name]['size'] == count*4
        i = symbols[name]['value']
        relocs = {k-i: v for k, v in refs.items() if i <= k < i+4*count}
        words = list(bound_blob(text[i:i+4*count], relocs))
        retail = list(struct.unpack_from(f'>{count}I', rom, entry-0x15000000+0x2D4B0))
        assert words == retail
        jal = struct.pack('>I', 0x0C000000 | ((entry >> 2) & 0x3FFFFFF))
        assert [p for p in range(0x2D4B0, 0x2275E0, 4) if rom[p:p+4] == jal] == sites
        if unit == '6B320':
            verify_mask(tmp, rom, source, words, retail)
        else:
            verify_camera(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
