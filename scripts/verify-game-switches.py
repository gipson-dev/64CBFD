"""Compare six compiler switch tables, linked destinations and SDK32 behavior."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
                               UC_MIPS_REG_PC, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT / 'conker'
UNITS = (
    ('texture_resolver', 0x1514306C, 0x800A562C, 6, 50),
    ('output_mode', 0x151441A4, 0x800A5648, 5, 86),
    ('secondary_output', 0x151442FC, 0x800A565C, 14, 120),
    ('mode_context_init', 0x15089BC0, 0x8009DA24, 8, 247),
    ('route_limit', 0x1508E6D0, 0x8009DA94, 63, 44),
    ('route_mode_code', 0x1508E780, 0x8009DB90, 57, 71),
)
OWNERS = ('src/game_16EE20.c', 'src/game/generated_B3020.c')


def check_object(raw, padded, spec, read, rom):
    unit, entry, base, count, words = spec
    name = f'func_{entry:08X}'
    body, refs = payload(raw, name)
    text, bindings = payload(padded, name)
    assert len(text) == 4*words and body == text, unit
    symbol = f'jtbl_{base:08X}_game'
    translated = {i: [(kind, symbol if s == '.rodata' else s) for kind, s in rows]
                  for i, rows in refs.items()}
    assert list(translated.items()) == list(bindings.items()), unit
    assert sum(s == symbol for rows in bindings.values() for _, s in rows) == 2
    rom.seek(entry - 0x15000000 + 0x2D4B0)
    assert read(entry, len(body)) == rom.read(len(body))
    parts = sections(raw)
    table = parts['.rodata'][1]
    relocs = parts['.rel.rodata'][1]
    assert len(relocs) == count*8
    rom.seek(base - 0x7FE5B540)
    original = rom.read(count*4)
    assert read(base, count*4) == original
    for index, (offset, info) in enumerate(struct.iter_unpack('>II', relocs)):
        assert offset == 4*index and info & 255 == 2  # R_MIPS_32
        sym = (info >> 8)*16
        string, value = struct.unpack_from('>II', parts['.symtab'][1], sym)
        assert parts['.strtab'][1][string:].split(b'\0', 1)[0] == b'.text' and value == 0
        delta, = struct.unpack_from('>I', table, offset)
        assert delta % 4 == 0 and delta < len(body)
        assert entry + delta == struct.unpack_from('>I', original, offset)[0], (unit, index)


def guest(read):
    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x400000)
    vm.mem_map(0x15000000, 0x200000)
    stack, stop = 0x70000, 0x15000100

    def put(addr, data):
        vm.mem_write(addr & 0x1FFFFFFF, data)

    def word(x):
        return struct.pack('>I', x & 0xFFFFFFFF)

    for _, entry, base, count, words in UNITS:
        put(entry, read(entry, words*4))
        put(base, read(base, count*4))

    def call(index, *args):
        for i, arg in enumerate(args):
            if i < 4:
                vm.reg_write(UC_MIPS_REG_A0+i, arg)
            else:
                put(stack+4*i, word(arg))
        vm.reg_write(UC_MIPS_REG_SP, stack)
        vm.reg_write(UC_MIPS_REG_RA, stop)
        vm.emu_start(UNITS[index][1], stop, count=1000)
        assert vm.reg_read(UC_MIPS_REG_PC) == stop and vm.reg_read(UC_MIPS_REG_SP) == stack
        return vm.reg_read(UC_MIPS_REG_V0)

    def helper(cpu, pc, size, user):
        if pc == 0x1509B570:
            assert cpu.reg_read(UC_MIPS_REG_A0) == key
            cpu.reg_write(UC_MIPS_REG_V0, 0x80040000 if success else 0)
        else:
            events.append(pc)

    for pc in (0x1509B570, 0x1508BC20):
        put(pc, word(0x03E00008)+word(0))
        vm.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    for addr, val in ((0x915B0, 90), (0x91514, 91), (0x91568, 92),
                      (0x90B60+12, 0x80030000), (0x30004, 93), (0x31004, 94)):
        put(addr, word(val))
    put(0xD23B0, word(0x80040000))
    output = []
    for selector in range(256):
        for value in (77, 0x80031000):
            put(0x32000, word(value))
            output.append(call(0, 0x32000, 1, 1, selector))
        for index in (1, 2):
            put(0x33000, bytes([255])*8)
            call(index, 0x33000, 0x33002, 0x33004, 0x33006, 11, 83, 255, 201,
                 22, 55, 111, 231, 149, selector)
            output.extend(struct.unpack('>4H', vm.mem_read(0x33000, 8)))
        output.append(call(4, selector))
        for key in (0xB8, 0xB9):
            put(0x416BC, struct.pack('>H', key))
            output.append(call(5, selector))
    put(0xE0BD0, bytes([1]))
    put(0x872B4, struct.pack('>f', 2.5))
    put(0x872FC, struct.pack('>f', 3.5))
    put(0x872F1, bytes([253]))
    for key in range(256):
        for success in (0, 1):
            events = []
            put(0xD2E48, word(key))
            put(0xD23B0, word(17))
            blank = bytes([0xAA])*0x1900
            put(0x40000, blank)
            assert call(3) == 0
            valid = success and key in (183, 184, 185, 186, 187, 189, 190)
            assert len(events) == int(valid)
            assert vm.mem_read(0xD23B0, 4) == word(0x80040000 if valid else 0 if success else 17)
            expected = bytearray(blank)
            if valid:
                struct.pack_into('>i', expected, 12, -3)
                struct.pack_into('>fh', expected, 0x16B8, 2.5, key)
                expected[0x1700:0x1705] = bytes(5)
                expected[0x1745] = 0
                for pos in (0x16C0, 0x17A8, 0x17E8, 0x1828, 0x1868):
                    expected[pos:pos+64] = struct.pack('>f', 3.5 if pos == 0x1868 else 0)*16
            assert vm.mem_read(0x40000, len(expected)) == expected, key
    return output


HARNESS = """
s32 D_800915B0=90, D_80091514=91, D_80091564[2]={0,92};
GameTextureSource D_80090B60[2];
s32 D_800D2E48, D_800D23B0;
s8 D_800E0BD0=1, D_800872F0[2]={0,-3};
f32 D_800872B0[2]={0,2.5f}, D_800872F8[2]={0,3.5f};
static s32 fallback[2]={0,93}, images[2]={0,94};
static u32 buffer[0x1900/4], expected[0x1900/4];
static int available, resets, bad;

u8 *func_1509B570(s32 key) {
    if (key != D_800D2E48) bad=1;
    return available ? (u8 *)buffer : NULL;
}
void func_1508BC20(void) { resets++; }

int run(void) {
    int i, j, k, pos=0;
    GameTextureSource source;
    s16 v[4];
    D_80090B60[1].unk0=(u32)fallback;
    D_800D23B0=(s32)buffer;
    if ((u32)images < 0x10000000) return 1;
    for (i=0; i<256; i++) {
        for (j=0; j<2; j++) {
            source.unk0=j ? (u32)images : 77;
            if ((u32)func_1514306C(&source,1,1,i) != answers[pos++]) return 2;
        }
        for (j=0; j<2; j++) {
            for (k=0; k<4; k++) v[k]=-1;
            (j ? func_151442FC : func_151441A4)(v,v+1,v+2,v+3,11,83,255,201,22,55,111,231,149,i);
            for (k=0; k<4; k++) if ((u16)v[k] != answers[pos++]) return 3;
        }
        if ((u32)func_1508E6D0(i) != answers[pos++]) return 4;
        for (j=0; j<2; j++) {
            *(s16 *)((u8 *)buffer+0x16BC)=0xB8+j;
            if ((u32)func_1508E780(i) != answers[pos++]) return 5;
        }
    }
    for (i=0; i<256; i++) for (available=0; available<2; available++) {
        int ok=available && i>=183 && i<=190 && i!=188;
        D_800D2E48=i;
        D_800D23B0=17;
        resets=0;
        for (j=0; j<0x1900/4; j++) expected[j]=buffer[j]=0xAAAAAAAA;
        if (func_15089BC0() || bad || resets!=ok) return 6;
        if (D_800D23B0!=(ok ? (s32)buffer : available ? 0 : 17)) return 7;
        if (ok) {
            expected[3]=(u32)-3;
            *(f32 *)&expected[0x16B8/4]=2.5f;
            *(s16 *)&expected[0x16BC/4]=i;
            for (j=0; j<5; j++) ((u8 *)expected)[0x1700+j]=0;
            ((u8 *)expected)[0x1745]=0;
            for (j=0; j<16; j++) {
                expected[0x16C0/4+j]=expected[0x17A8/4+j]=0;
                expected[0x17E8/4+j]=expected[0x1828/4+j]=0;
                *(f32 *)&expected[0x1868/4+j]=3.5f;
            }
        }
        for (j=0; j<0x1900/4; j++) if (buffer[j]!=expected[j]) return 8;
    }
    return 0;
}
"""


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()

    def read(addr, size):
        offset = elf_slot_offset(elf, addr, size)
        return elf[offset:offset+size]

    owners = [Path('build/'+f+'.o') for f in OWNERS]
    if not private:
        dry = subprocess.check_output(['make', '-nB', *owners], cwd=C, text=True)
    sources = private or C/'src/game/translation_units'
    with tempfile.TemporaryDirectory(dir=C/'build') as temp, (C/'conker.us.bin').open('rb') as rom:
        tmp = Path(temp)
        for i, spec in enumerate(UNITS):
            unit = spec[0]
            if private:
                padded = private/(Path(OWNERS[i//3]).stem+'.o')
                raw = Path(str(padded)+'.'+unit+'.compact')
            else:
                padded = C/owners[i//3]
                cmd, = [shlex.split(part) for line in dry.splitlines() for part in line.split(' && ')
                        if part.startswith('../ido/') and '/'+unit+'.c' in part]
                raw = tmp/(unit+'.o')
                cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
                subprocess.run(cmd, cwd=C, check=True)
            check_object(raw, padded, spec, read, rom)
        answers = guest(read)
        fixture = 'static const unsigned answers[]={' + ','.join(map(str, answers)) + '};\n'
        test = tmp/'native.c'
        test.write_text(fixture + '\n'.join((sources/(u+'.c')).read_text() for u, *_ in UNITS)
                        + HARNESS + START)
        for opt in ('-O0', '-O2', '-O3'):
            # Kind 6 distinguishes inline IDs from addresses at 0x10000000.
            subprocess.run(native_command(opt)+['-I', private or C/'include', '-mstackrealign',
                           '-fno-strict-aliasing', '-Wl,-Ttext-segment=0x18000000',
                           test, '-o', tmp/'native'], cwd=ROOT, check=True)
            subprocess.run([tmp/'native'], check=True)
    print('Verified 618 words, 153 jump entries, 256 selectors and 512 asset lookups')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
