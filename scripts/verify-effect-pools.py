"""Verify the radial spray and effect payload against the US build and SDK32."""
import csv
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_radial_spray import replay

C = ROOT / 'conker'
UNITS = [
    ('radial_spray', 0x1514B034, 204, 0x800A5810, 9),
    ('effect_payload', 0x1514B8E4, 201, 0x800A5860, 10),
]


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    obj = private/'generated_176A00.o' if private else C/'build/src/game/generated_176A00.c.o'
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        guards = {row['function'] for row in csv.DictReader(ledger)}
    for unit, entry, count, address, size in UNITS:
        name, base = f'func_{entry:08X}', f'D_{address:08X}'
        assert name not in guards and syms[name] == entry and syms[base] == address
        data, refs = payload(obj, name)
        assert len(data) == 4*count
        start = elf_slot_offset(elf, entry, len(data))
        off = entry - 0x15000000 + 0x2D4B0
        words = bound_blob(data, refs, syms, elf_order=True)
        assert struct.pack(f'>{count}I', *words) == elf[start:start+len(data)] == rom[off:off+len(data)]
        pos = elf_slot_offset(elf, address, size*4)
        literals = elf[pos:pos+size*4]
        orig = 0x24A2C8 + address - 0x800A5808
        assert literals == rom[orig:orig+size*4]
        if private:
            raw = Path(str(obj)+'.'+unit+'.compact')
            body, original = payload(raw, name)
            translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                          for i, rows in original.items()}
            assert body == data and list(translated.items()) == list(refs.items())
            assert sections(raw)['.rodata'][1][:size*4] == literals
        pairs = [i for i, rows in refs.items() if rows[0][1] == base]
        assert len(pairs) == size*2
        assert sorted(int.from_bytes(data[i+2:i+4], 'big') for i in pairs[1::2]) == list(range(0, size*4, 4))
        for address in range(0x80408000-size*4, 0x80408004, 4):
            moved = bound_blob(data, refs, {**syms, base: address}, elf_order=True)
            for hi, lo in zip(pairs[::2], pairs[1::2]):
                assert refs[hi] == [('R_MIPS_HI16', base)] and refs[lo] == [('R_MIPS_LO16', base)]
                actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
                assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
        if unit == 'radial_spray':
            seen, rows = replay(words, rom[0x24A2C8:0x24A2F4])
            assert len(seen) == 202 and list(map(len, rows)) == [0, 0, 16, 18, 21, 24, 26, 27]*4
        else:
            guest_effect(elf[start:start+len(data)], literals, syms)
        print(name, 'words and literal pairs verified', flush=True)


def guest_effect(code, literals, syms):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn import mips_const as reg

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10022000, 4096)
    cpu.mem_write(0x1514B8E4, code)
    cpu.mem_write(0xA5860, literals)
    pos, size, delta, child, sp, end = 0x100000, 0x101000, 0x102000, 0x110000, 0x180000, 0x190000
    cpu.mem_write(pos, struct.pack('>3f', 2, 4, 6))
    cpu.mem_write(size, struct.pack('>2f', 1, 1))
    cpu.mem_write(delta, struct.pack('>3f', 1, 2, 3))

    def hook(m, pc, length, user):
        calls.append(pc)
        a, b, c, d = (m.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        if pc == syms['func_150ADA20']:
            value = variant
        elif pc == syms['func_1513D2F0']:
            assert (b, c, d) == (syms['D_800A4AA0'], 5, 6)
            assert struct.unpack('>8I', m.mem_read(m.reg_read(reg.UC_MIPS_REG_SP)+16, 32)) == (
                7, 28, (variant & 1) | 2, 0, 0, 88, 8, 9)
            desc = m.mem_read(a, 88)
            assert desc[0] == 12 and desc[68] == variant
            assert struct.unpack_from('>hh', desc, 2) == (0x2203, 300 if variant & 4 else 17)
            assert struct.unpack_from('>hh', desc, 84) == (-12, 31)
            value = child if variant & 1 else 0
        else:
            assert a == child+272 and c == 80
            m.mem_write(a, bytes(m.mem_read(b, c)))
            value = a
        m.reg_write(reg.UC_MIPS_REG_V0, value)

    sequence = [syms[n] for n in ('func_150ADA20', 'func_1513D2F0', 'memcpy')]
    for pc in sequence:
        cpu.mem_write(pc, bytes.fromhex('03e0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    for variant in range(256):
        calls = []
        cpu.mem_write(child+272, b'X'*80)
        cpu.mem_write(sp+16, struct.pack('>I3f10I', delta if variant & 2 else 0,
                      10, 11, 12, 5, 6, 7, 12, variant >> 3, 0xFFFFFFF4, 31, 8, 8, 9))
        for i, arg in enumerate((pos, size, 0xFFFFFFFF if variant & 4 else 17, variant)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, arg)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, end)
        cpu.emu_start(0x1514B8E4, end, count=320)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert calls == sequence[:2+(variant & 1)]
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == (child if variant & 1 else 0)
        expected = b'X'*80
        if variant & 1:
            floats = struct.unpack('>10f', literals)
            expected = struct.pack('>20f', *(floats[i] for i in (3, 6, 4, 7, 5, 9, 8)),
                                   0, 0, floats[1], floats[2], floats[0], 0, floats[0],
                                   *((1, 2, 3) if variant & 2 else (0, 0, 0)), 10, 11, 12)
        assert cpu.mem_read(child+272, 80) == expected
    print('256 guest allocation and payload cases passed')


HARNESS = """
u8 D_800A4AA0[4];
static u32 child[92];
static int variant, bad, calls, copies;
void *memcpy(void *dst, const void *src, size_t n) {
    copies++;
    bad |= dst!=child+68 || n!=80;
    for (size_t i=0;i<n;i++) ((u8 *)dst)[i]=((const u8 *)src)[i];
    return dst;
}
s32 func_150ADA20(void) { return variant; }
void *func_1513D2F0(void *arg, s32 b, u8 c, u8 d, u8 e, u8 f, u8 g, s32 h,
                   s32 i, s32 j, u8 k, s32 l) {
    Request1514B8E4 *r=arg;
    calls++;
    bad |= r->kind!=12 || r->type!=0x2203 || r->life!=((variant&4)?300:17) ||
           r->end.unk4!=104 || r->opacity!=(u8)variant || r->mask!=7 ||
           r->first!=-12 || r->second!=31 || g!=((variant&1)|2) || j!=88 ||
           c!=5 || d!=6 || e!=7 || f!=28 || k!=8 || l!=9;
    return variant&1 ? child : 0;
}
static int run(void) {
    float position[]={2,4,6}, size[]={1,1};
    struct17 offset={1,2,3};
    for (variant=0;variant<256;variant++) {
        int enabled=variant&1;
        copies=calls=0;
        u8 *result=func_1514B8E4(position,size,variant&4?-1:17,variant,
            variant&2?&offset:0,10,11,12,5,6,7,12,variant>>3,-12,31,8,8,9);
        if(bad || result!=(enabled?(u8 *)child:0) || calls!=1 || copies!=enabled) return 1;
        if(enabled) {
            static const u32 expected[]={0x4170b96f,0x3ecad752,0x40bbc3d6,0x3dd58454,
                0x4141c87a,0x3eb026c8,0x3f050d7e,0,0,0x45d26800,0x468fc800,0x4678fc00,0,0x4678fc00};
            for(int i=0;i<14;i++) if(child[68+i]!=expected[i]) return 1;
            Payload1514B8E4 *p=(Payload1514B8E4 *)(child+68);
            if(p->offset.unk0!=(variant&2?1:0) || p->offset.unk4!=(variant&2?2:0) ||
               p->offset.unk8!=(variant&2?3:0) || p->x!=10 || p->y!=11 || p->z!=12) return 1;
        }
    }
    return 0;
}
__attribute__((noreturn)) void _start(void) {
    int result=run();
    __asm__ volatile("int $0x80"::"a"(1),"b"(result):"memory");
    __builtin_unreachable();
}
"""


def native(tmp, private=None):
    body = (private/'effect.c' if private else C/'src/game/effect_payload.c').read_text()
    path, exe = tmp/'effect.c', tmp/'effect'
    for opt in ('-O0', '-O2', '-O3'):
        for factor in ('15.04527187f', '14.0f'):
            path.write_text(body.replace('15.04527187f', factor) + HARNESS)
            subprocess.run(native_command(opt)+['-mstackrealign', '-fno-strict-aliasing', path,
                                                '-o', exe], cwd=ROOT, check=True)
            assert subprocess.run([exe]).returncode == int(factor == '14.0f')
    print('256 SDK32 payload cases and a changed scale rejected at each optimization')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
    with tempfile.TemporaryDirectory(dir=C/'build') as tmp:
        native(Path(tmp))
