"""Validate the mode-8 camera sentinel at build time and exercise the installed camera."""
import subprocess
import csv
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import ELF_HEADER, SECTION_HEADER, parse_object, read_c_string

GAME = ROOT / 'conker'
POOL = 0x800A3448
TARGETS = [(0x15121C80, 1092, 0x298, 0x29C)]


def check_pool(obj):
    data = obj.read_bytes()
    header = ELF_HEADER.unpack_from(data)
    if header[0][:6] != b'\x7fELF\x01\x02' or header[1:3] != (1, 8):
        raise ValueError('Expected big-endian MIPS ELF32 relocatable object')
    sections = [SECTION_HEADER.unpack_from(data, header[6] + i * header[11])
                for i in range(header[12])]
    names = sections[header[13]]
    strings = data[names[4]:names[4] + names[5]]
    pool, = [s for s in sections if read_c_string(strings, s[0]) == '.rodata']
    literals = data[pool[4]:pool[4] + pool[5]]
    if pool[1] != 1 or pool[2] & 3 != 2 or literals != struct.pack('>f12x', 999.0):
        raise ValueError('Expected one read-only 999.0f sentinel and alignment padding')
    if any(s[1] in (4, 9) and s[5] and sections[s[7]] == pool for s in sections):
        raise ValueError('Unexpected relocation inside the literal pool')
    text, symbols, refs = parse_object(obj)
    expected = {}
    for index, (entry, size, high, low) in enumerate(TARGETS):
        symbol = symbols[f'func_{entry:08X}']
        start = symbol['value']
        if (symbol['size'] != size or text[start+high+2:start+high+4] != bytes(2)
                or text[start+low+2:start+low+4] != struct.pack('>H', 4 * index)):
            raise ValueError('Heading literal addend or function extent changed')
        expected[start + high] = [('R_MIPS_HI16', '.rodata')]
        expected[start + low] = [('R_MIPS_LO16', '.rodata')]
    if {k: v for k, v in refs.items() if any(n == '.rodata' for _, n in v)} != expected:
        raise ValueError('Unexpected heading literal references')
    return text, symbols, refs


def native(tmp, source):
    from tools.tests.test_game_projected_packet_draw import native_command
    from tools.tests.test_game_row_destination_fill import START

    harness = r'''
u8 D_800BE616, D_800BEA0C;
f32 D_800A3440 = 0.01745329238f, D_800A3444 = .02f, D_800A344C = 2.8f;
f32 D_800A3450 = 2.2f, D_800A3454 = 0.01745329238f;
static struct108 cam;
static struct127 actor, view;
static u16 lockFlag;
static int tail, failed;
static float expected;
void func_150495B0(f32 *v,f32 target,f32 *rate,f32 speed,f32 limit,f32 dt) {
    *v=target; *rate=speed;
}
void func_15049688(f32 *v,f32 target,f32 *rate,f32 speed,f32 limit,f32 dt) {
    *v=target; *rate=speed;
}
void func_15048758(f32 *v) { if (*v!=expected) failed=1; *v=77; }
void func_1512A390(void *p) { if (p!=&cam || tail++!=0) failed=1; }
void func_15123A54(void *p) { if (p!=&cam || tail++!=1) failed=1; }
void func_1512E140(void *p) { if (p!=&cam || tail++!=2) failed=1; }
#define FIELD(p,t,k) (*(t *)((u8 *)&p+(k)))
static int run(void) {
    int modes[]={1,9,59,56,57,55,18,28};
    cam.unk36C=&lockFlag; cam.unk3D0=&actor; cam.unk3D4=&view;
    actor.unk40=240; actor.unk7C=0xC000;
    FIELD(actor,s32,0x2E4)=100<<16;
    FIELD(view,s16,0x12)=-8192;
    for(int m=0;m<8;m++) for(int lock=0;lock<4;lock++) for(int flags=0;flags<16;flags++) {
        int mode=modes[m], active=flags&1, focus=!!(flags&2), snap=!!(flags&4), blocked=!!(flags&8);
        int direct=lock!=3 && (active || mode==9 || mode==59) && focus;
        int skip=!direct && blocked && snap;
        int override=!direct && snap && !blocked && !active;
        int heading=direct ? 60 : skip || (!snap && blocked) ? 33 : override ? 42 : 77;
        tail=0;
        lockFlag=(lock&2)?16:0;
        cam.unk5F0=(lock&1)?16:0; cam.unk23E=mode; cam.unk23C=snap;
        cam.unk698=blocked && snap; cam.unk84=lock==1?0x200000:0;
        FIELD(cam,u8,0x600)=lock==2; cam.unk7B4=.5f; cam.unk37C=33; cam.unk39C=0;
        D_800BE616=active; D_800BEA0C=blocked;
        FIELD(view,u8,0x1B3)=focus; FIELD(view,f32,0x18C)=active?999:42;
        for(int i=0;i<3;i++) FIELD(view,f32,0x160+i*4)=i+1;
        for(int i=0;i<6;i++) FIELD(cam,f32,0x2F8+i*4)=0;
        expected=318-2*(lock==3 && mode!=28)+45*(mode!=1 && mode!=28);
        func_15121C80(&cam,12);
        if (tail!=3 || failed || cam.unk37C!=heading ||
            cam.unk39C!=(skip?0:heading*D_800A3440)) return 1;
        if (FIELD(view,f32,0x18C)!=(active || override ? 999 : 42)) return 2;
        for(int i=0;i<6;i++) if (FIELD(cam,f32,0x2F8+i*4)!=(override?i%3+1:0)) return 3;
    }
    return 0;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'heading.c', tmp / 'heading'
    for opt in ('-O0', '-O2', '-O3'):
        path.write_text(source + '\n' + harness)
        subprocess.run(native_command(opt) + ['-fno-strict-aliasing', path, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
    print('512 native fixtures per profile passed')


def verify(tmp):
    from tools.experiments.game_remaining_donor_candidates import compile_owner
    from tools.experiments.game_path_heading_turn_roles import bound_blob
    from tools.tests.test_game_mode8_heading_match import ModeEightHeadingTests

    source = (GAME / 'src/game/generated_14F130.c').read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == 'func_15121C80' for r in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'heading')
    text, symbols, refs = check_pool(obj)
    addresses = {n: int(n.split('_')[1], 16) if n != '.rodata' else POOL
                 for rows in refs.values() for _, n in rows}
    words = bound_blob(text, refs, addresses)
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert tuple(words) == struct.unpack_from('>276I', rom, 0x14F130)
    changed = obj.read_bytes().replace(struct.pack('>f', 999), struct.pack('>f', 998))
    bad = tmp / 'bad.o'
    bad.write_bytes(changed)
    try:
        check_pool(bad)
    except ValueError as error:
        assert 'sentinel' in str(error)
    else:
        raise AssertionError('Accepted a changed sentinel')
    ModeEightHeadingTests().test_heading()
    print('Raw, linked and guest checks passed', flush=True)
    native(tmp, source)


if __name__ == '__main__':
    if len(sys.argv) == 2:
        check_pool(Path(sys.argv[1]))
    elif len(sys.argv) == 1 and __debug__:
        with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
            verify(Path(directory))
    else:
        raise SystemExit('Usage: verify-mode8-heading.py [compact-object]')
