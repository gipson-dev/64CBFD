"""Replay trail sampling through the retail dispatcher and compare SDK32 C."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ENTRY, SITE = 0x150F81BC, 0x15132264
UNIT = 'src/game/generated_124920.c'
NAME = 'func_150F81BC'


def guest(code, constants, dispatch):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10020000, 0x10000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(SITE, dispatch)
    cpu.mem_write(0xA1BE0, constants)
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    actor, source, child, stack = 0x30000, 0x40000, 0x50000, 0x100000
    base = stack + struct.unpack_from('>h', code, 2)[0]
    coverage, vectors = set(), []

    def read(p, n=4):
        return int.from_bytes(cpu.mem_read(p, n), 'big')

    def put(p, value):
        cpu.mem_write(p, struct.pack('>f', value))

    def visit(cpu, pc, size, _):
        nonlocal number
        if ENTRY <= pc < ENTRY+996:
            coverage.add((pc-ENTRY)//4)
            return
        if pc in (SITE, SITE+4):
            return
        a, b, c, d = [cpu.reg_read(reg.UC_MIPS_REG_A0+j) for j in range(4)]
        ret = 1
        if pc == 0x15145128:
            assert (a, b, c, d) == tuple(base+j for j in (320, 300, 316, 312))
            calls.extend([1]+[read(a+j*4) for j in range(3)])
            ret = int(distance != 0)
            if ret:
                put(c, distance)
                put(d, 1/distance)
                inverse = struct.unpack('>f', cpu.mem_read(d, 4))[0]
                for j in range(3):
                    put(b+4*j, struct.unpack('>f', cpu.mem_read(a+4*j, 4))[0]*inverse)
        elif pc == 0x15146078:
            assert (a, b, c) == tuple(base+j for j in (320, 152, 164))
            calls.extend([2]+[read(a+j*4) for j in range(3)])
            for j in range(6):
                put(b+4*j, j*1.5-i)
        elif pc == 0x1513D2F0:
            assert (a, b) == (base+196, 0x800A4AA0)
            number += 1
            ret = child if (i+number) % 3 else 0
            calls.extend([3, c, d]+[read(base+16+4*j) for j in range(8)])
            fields = [(0, 1), (1, 1), (2, 2), (4, 2), (8, 4), (12, 4)]
            fields += [(j, 1) for j in range(16, 20)] + [(j, 4) for j in range(20, 68, 4)]
            fields += [(j, 1) for j in range(68, 72)] + [(72, 4), (76, 1), (80, 4)]
            calls.extend(read(a+j, n) for j, n in fields)
            calls.append(int(bool(ret)))
        elif pc == 0x10022EC0:
            assert (a, b, c) == (child+272, base+152, 44)
            calls.extend([4]+[read(b+4*j) for j in range(11)])
            cpu.mem_write(a, bytes(cpu.mem_read(b, c)))
            ret = a
        else:
            raise AssertionError(hex(pc))
        cpu.reg_write(reg.UC_MIPS_REG_V0, ret)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, visit)
    for i in range(128):
        calls, number = [], 0
        distance = (0, 19, 20, 20.25, 40, 41, 65, 103)[i % 8]
        age = (0, 5, 26, 27, 40, -400000000, -900000000, 12)[i//8 % 8]
        cpu.mem_write(stack-512, b'\xa5'*512)
        cpu.mem_write(actor+1, bytes([i]))
        cpu.mem_write(actor+12, bytes([255-i]))
        cpu.mem_write(actor+368, struct.pack('>I', source))
        put(actor+384, age)
        put(0xBE9A4, 1.25)
        for j in range(3):
            put(source+4*j, 12*j + (distance*(-1 if i & 64 else 1) if j == i % 3 else 0))
            put(source+12+4*j, 3*j-i)
            put(actor+372+4*j, 12*j)
        cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_T9, ENTRY)
        cpu.emu_start(SITE, SITE+8, count=1800)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == SITE+8
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1 and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert number == (0, 0, 0, 1, 1, 2, 3, 5)[i % 8]
        calls.extend(read(actor+j) for j in (56, 60, 64, 32, 36, 40, 372, 376, 380, 384))
        vectors.append(calls)
    print('guest cases', len(vectors), 'unvisited words', sorted(set(range(249))-coverage))
    assert set(range(249))-coverage == {188}
    return vectors


HEADER = r'''#include <ultra64.h>
#include "structs.h"
#include "libc/string.h"
typedef struct { f32 x,y,z; } OwnerEffectVector150F802C;
OwnerEffectVector150F802C D_800A5480;
f32 D_800BE9A4=1.25f;
'''

HARNESS = r'''static int i,err,pos;
static unsigned next(void){if(pos>=lengths[i]){err=1;return 0;}return rows[i][pos++];}
static void check(u32 x){if(x!=next())err=1;}
typedef union {u32 u; f32 f;} Word;
static void checkf(f32 f){Word w={.f=f};check(w.u);}
static u8 result[0x160];
u8 D_800A4AA0[4];
s32 func_15145128(struct17 *delta,struct17 *dir,f32 *length,f32 *inverse){
 check(1);f32 *v=(f32*)delta;f32 s=0;
 for(int j=0;j<3;j++){checkf(v[j]);s+=v[j]*v[j];}
 if(!s)return 0;
 *length=__builtin_sqrtf(s);*inverse=1.0f / *length;
 for(int j=0;j<3;j++)((f32*)dir)[j]=v[j]* *inverse;
 return 1;
}
s32 func_15146078(struct17 *delta,struct17 *a,struct17 *b){
 check(2);
 for(int j=0;j<3;j++){checkf(((f32*)delta)[j]);((f32*)a)[j]=j*1.5f-i;((f32*)b)[j]=(j+3)*1.5f-i;}
 return 1;
}
void *memcpy(void *a,const void *b,size_t n){
 check(4);if(n!=44||a!=result+0x110)err=1;
 for(int j=0;j<11;j++)check(((u32*)b)[j]);
 for(size_t j=0;j<n;j++)((u8*)a)[j]=((u8*)b)[j];
 return a;
}
void *func_1513D2F0(void *arg,s32 table,u8 a,u8 b,u8 c,u8 d,u8 e,s32 f,s32 g,s32 h,u8 k,s32 l){
 TrailRequest150F81BC *p=arg;
 if(table!=(s32)D_800A4AA0 || sizeof(*p)!=88)err=1;
 check(3);check(a);check(b);check(c);check(d);check(e);check(f);check(g);check(h);check(k);check(l);
 check(p->kind);check(p->mode);check((u16)p->type);check((u16)p->life);check(p->user);check(p->phase);
 for(int j=0;j<4;j++)check(p->color[j]);
 for(int j=5;j<17;j++)check(((u32*)arg)[j]);
 check(p->opacity);check(p->alpha);check(p->zero46);check(p->mask);check(p->zero48);check(p->value4C);check(p->zero50);
 return next()?result:0;
}
static int test(void){
 static f32 distances[]={0,19,20,20.25f,40,41,65,103};
 static f32 ages[]={0,5,26,27,40,-400000000,-900000000,12};
 static u8 actor[400];
 for(i=0;i<128;i++){
  pos=err=0;
  f32 source[6];Trail150F81BC *p=(void*)(actor+368);
  actor[1]=i;actor[12]=255-i;p->source=source;p->age=ages[i/8%8];
  for(int j=0;j<3;j++){
   source[j]=12*j+(j==i%3?distances[i%8]*(i&64?-1:1):0);
   source[j+3]=3*j-i;((f32*)&p->previous)[j]=12*j;
  }
  if(func_150F81BC(actor)!=1)return 2;
  for(int j=0;j<3;j++)checkf(((f32*)(actor+56))[j]);
  for(int j=0;j<3;j++)checkf(((f32*)(actor+32))[j]);
  for(int j=0;j<3;j++)checkf(((f32*)&p->previous)[j]);
  checkf(p->age);
  if(err||pos!=lengths[i])return 2;
 }
 return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void){int ret=test();asm volatile("int $0x80"::"a"(1),"b"(ret));__builtin_unreachable();}
'''

def native(tmp, source, vectors):
    text = source.read_text()
    start = text.index('extern u8 D_800A4AA0')
    end = text.index('\n}', text.index('s32 func_150F81BC(', start))+2
    body = text[start:end]
    rows = ',\n'.join('{' + ','.join(map(str, row)) + '}' for row in vectors)
    lengths = ','.join(str(len(row)) for row in vectors)
    data = f'static unsigned rows[128][300]={{\n{rows}\n}};\nstatic int lengths[]={{ {lengths} }};\n'
    path, exe = tmp/'samples.c', tmp/'samples'
    for opt in ('-O0', '-O2', '-O3'):
        for old, new in [('', ''), ('20.0f', '19.0f'), ('0x4404', '0x4405'), ('age -=', 'age +=')]:
            assert old in body
            path.write_text(HEADER + body.replace(old, new) + '\n' + data + HARNESS)
            subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                            '-fno-builtin', '-fno-math-errno', '-o', exe, path], cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=10).returncode == (2 if old else 0)
    print('128 SDK32 cases and three controls per profile passed')


def replay(tmp, source, ledger):
    target = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(l) for l in plan.splitlines() if ' -o '+target+'.compact ' in l and '/cc -c ' in l]
    obj = tmp/'samples.o'
    subprocess.run([*cmd[:-2], obj, source], cwd=GAME, check=True)
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}

    def checked(address, size, offset):
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return elf[pos:pos+size]

    constants = checked(0x800A1BE0, 24, 0x2466A0)
    assert sections(obj)['.rodata'][1][:24] == constants
    assert checked(0x80089900, 4, 0x22E3C0) == struct.pack('>I', ENTRY)
    dispatch = checked(SITE, 8, SITE-0x14FD2B50)
    assert dispatch == bytes.fromhex('0320f80900000000')
    assert elf[elf_slot_offset(elf, 0x800A5480, 12):][:12] == bytes(12)
    retail = checked(ENTRY, 996, 0x12566C)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME/target, NAME)
    assert len(code) == len(fitted) == 996 and len(refs) == len(bindings) == 22
    with ledger.open() as stream:
        guards = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    offsets = [int(row['offset'], 0) for row in guards]
    assert len(offsets) == 16
    assert offsets == [i for i in range(0, 996, 4)
                       if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    for row, offset in zip(guards, offsets):
        for field, data, rel in [('expected', code, refs), ('replacement', fitted, bindings)]:
            assert int(row[field], 0) == struct.unpack_from('>I', data, offset)[0]
            assert row[field+'_relocations'] == ('+'.join(k+':'+n for k, n in rel.get(offset, [])) or '-')
    raw = struct.pack('>249I', *bound_blob(code, refs, dict(symbols, **{'.rodata': 0x800A1BE0})))
    assert struct.pack('>249I', *bound_blob(fitted, bindings, symbols)) == retail
    assert [i for i in range(249) if raw[4*i:4*i+4] != retail[4*i:4*i+4]] == [0, 81, 225, 248]
    vectors = guest(retail, constants, dispatch)
    assert guest(raw, constants, dispatch) == vectors
    native(tmp, source, vectors)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        replay(Path(directory), GAME / UNIT, GAME / 'retail_word_patches.us.csv')
