"""Verify the actor and surface emitters against the US build and SDK32."""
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
from tools.tests import test_game_surface_emitter as surface

C = ROOT / 'conker'
UNITS = [
    ('E8C10', 'actor_side_particle', 0x150BCBBC, 255, 0x8009FEE4, 5),
    ('FC5F0', 'surface_emitter', 0x150CF140, 209, 0x800A0848, 4),
]


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        guards = {row['function'] for row in csv.DictReader(ledger)}
    for owner, unit, entry, count, address, size in UNITS:
        obj = private/f'generated_{owner}.o' if private else C/f'build/src/game/generated_{owner}.c.o'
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
        orig = 0x2449A4 + address - 0x8009FEE4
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
        if owner == 'E8C10':
            rows = actor_guest(elf[start:start+len(data)], literals, syms)
        else:
            surface.SurfaceEmitterTests.setUpClass()
            surface.SurfaceEmitterTests().test_paths()
        # Both neighboring functions now emit directly. Verify all
        # loads from the retained pool independently of the split bodies.
        peer, anchor, length = (('func_150BD070', 0x8009FEFC, 64) if owner == 'E8C10'
                                else ('func_150CF800', 0x800A0860, 24))
        assert peer not in guards
        body, bindings = payload(obj, peer)
        start = elf_slot_offset(elf, syms[peer], len(body))
        off = syms[peer] - 0x15000000 + 0x2D4B0
        assert bytes(elf[start:start+len(body)]) == rom[off:off+len(body)]
        assert struct.pack(f'>{len(body)//4}I', *bound_blob(body, bindings, syms, elf_order=True)) == rom[off:off+len(body)]
        start = elf_slot_offset(elf, anchor, length)
        off = 0x2449A4 + anchor - 0x8009FEE4
        assert elf[start:start+length] == rom[off:off+length]
        if private:
            assert sections(Path(str(obj)+'.compact'))['.rodata'][1][:length] == rom[off:off+length]
        offsets = [int.from_bytes(body[i+2:i+4], 'big') for i, r in bindings.items()
                   if r == [('R_MIPS_LO16', f'D_{anchor:08X}')]]
        assert sorted(offsets) == list(range(0, length, 4))
        print(name, 'and', peer, 'verified')
    return rows


def actor_guest(code, literals, syms):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn import mips_const as reg

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x150BCBBC, code)
    cpu.mem_write(0x9FEE4, literals)
    actor, sp, end = 0x100000, 0x180000, 0x190000
    rng, frac, sine, submit = [syms[n] for n in
                              ('func_150ADA20', 'func_150ADA68', 'func_151423D8', 'func_15132A4C')]

    def hook(m, pc, length, user):
        calls.append(pc)
        a = m.reg_read(reg.UC_MIPS_REG_A0)
        if pc == rng:
            result = [case >> 2, case*29, case >> 3, case*7][calls.count(rng)-1]
        elif pc == submit:
            assert [m.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(1, 4)] == [3, 255, 0]
            assert struct.unpack('>II', m.mem_read(m.reg_read(reg.UC_MIPS_REG_SP)+16, 8)) == (255, 0)
            desc = m.mem_read(a, 124)
            assert struct.unpack_from('>IhH', desc, 80) == (0x29E9, 150, 1)
            # Exclude all uninitialized descriptor holes from the native comparison.
            records.append(struct.unpack_from('>21I', desc) + (struct.unpack_from('>h', desc, 114)[0],))
            result = 0x120000 if case & 16 else 0
        else:
            value = ((case+calls.count(frac)*3) % 16)/16 if pc == frac else ((a & 255)-128)/128
            result = struct.unpack('>I', struct.pack('>f', value))[0]
        m.reg_write(reg.UC_MIPS_REG_V0, result)

    for pc in (rng, frac, sine, submit):
        cpu.mem_write(pc, bytes.fromhex('03e00008' + ('44820000' if pc in (frac, sine) else '00000000')))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    records = []
    for case in range(256):
        calls = []
        cpu.mem_write(actor, struct.pack('>IB', case & 2, 32 if case & 1 else 17))
        cpu.mem_write(actor+20, struct.pack('>fff', 2, -3, 9))
        cpu.mem_write(actor+118, struct.pack('>H', case << 8))
        cpu.mem_write(actor+228, struct.pack('>hh', 8, 16))
        cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, end)
        cpu.emu_start(0x150BCBBC, end, count=400)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        if not case & 1:
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1
        expected = [] if case & 3 != 3 else [rng]
        if case & 7 == 7:
            expected = [rng, rng, sine, sine] + [frac]*3 + [rng]*2 + [sine]*2 + [frac]*8 + [submit]
        assert calls == expected, (case, calls)
    assert len(records) == 32
    return records


HARNESS = """
static int id, ni, nf, count, failed;
static u32 actor[64];
s32 func_150ADA20(void) {
    int draws[] = {id >> 2, id*29, id >> 3, id*7};
    return draws[ni++];
}
f32 func_150ADA68(void) { return ((id+(++nf)*3)%16)/16.0f; }
f32 func_151423D8(u8 angle) { return ((int)angle-128)/128.0f; }
void *func_15132A4C(void *input, s32 a, s32 b, s32 c, u8 d, s32 e) {
    ActorEmitterDescriptorE8C10 *p = input;
    if (count>=32 || a!=3 || b!=255 || c!=0 || d!=255 || e!=0 ||
        p->duration!=150 || p->resource!=1 || (u32)p->field72!=expected[count][21]) failed=1;
    for(int i=0; i<21; i++) {
        u32 value;
        __builtin_memcpy(&value,(u8 *)input+i*4,4);
        if(count>=32 || value!=expected[count][i]) failed=1;
    }
    count++;
    return id&16 ? actor : NULL;
}
static int run(void) {
    for(id=0; id<256; id++) {
        u8 *p=(u8 *)actor;
        ni=nf=0;
        actor[0]=id&2;
        p[4]=(id&1)?32:17;
        *(f32 *)(p+20)=2;
        *(f32 *)(p+24)=-3;
        *(f32 *)(p+28)=9;
        *(u16 *)(p+118)=id<<8;
        *(s16 *)(p+228)=8;
        *(s16 *)(p+230)=16;
        if(id&1) {
            /* The retail wrapper discards v0 on these paths. */
            func_150BCBBC(p);
        } else if(func_150BCBBC(p)!=1) return 1;
        if(ni!=((id&7)==7?4:(id&3)==3?1:0) || nf!=((id&7)==7?11:0)) return 1;
    }
    return failed || count!=32;
}
__attribute__((noreturn)) void _start(void) {
    int result=run();
    __asm__ volatile("int $0x80"::"a"(1),"b"(result):"memory");
    __builtin_unreachable();
}
"""


def native(tmp, rows, private=None):
    folder = private or C/'src/game'
    actor = (folder/'actor_side_particle.c').read_text()
    emitter = (folder/'surface_emitter.c').read_text()
    expected = 'static const u32 expected[][22]={\n' + ',\n'.join(
        '{'+','.join(hex(x) for x in row)+'}' for row in rows) + '};\n'
    path, exe = tmp/'actor.c', tmp/'actor'
    assert surface.vectors(tmp) == 146
    for opt in ('-O0', '-O2', '-O3'):
        assert surface.execute(emitter, tmp, opt) == 0
        for size in ('0.03f', '0.04f'):
            path.write_text(actor.replace('0.03f', size) + expected + HARNESS)
            flags = ['-I', private] if private else []
            subprocess.run(native_command(opt)+flags+['-mstackrealign', '-fno-strict-aliasing',
                           '-Wno-return-type', path, '-o', exe], cwd=ROOT, check=True)
            assert subprocess.run([exe]).returncode == int(size == '0.04f')
    print('SDK32 actor and surface cases passed at O0, O2 and O3')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=C/'build') as tmp:
        native(Path(tmp), verify())
