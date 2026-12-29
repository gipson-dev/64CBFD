#!/usr/bin/env python3
"""Verify radial effects and linked billboard trails against the guest model on both images."""
from pathlib import Path
import runpy
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
from tools.tests import game_record_radial_effect_15013de8_reference as radial
from unicorn import *
from unicorn.mips_const import *
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game_40490.c.o": [("func_15013DE8", 436, 22)],
    "build/src/game/generated_100810.c.o": [("func_150D3A68", 1388, 18)],
}


def trail_trace(text, data):
    base, parent = 0x150D3A68, 0x15147740

    c=Uc(UC_ARCH_MIPS,UC_MODE_BIG_ENDIAN|UC_MODE_MIPS32)
    c.mem_map(0x1000f000,0x1000);c.mem_map(0x10022000,0x1000);c.mem_map(0,0x200000);c.mem_map(0x15000000,0x200000)
    c.mem_write(0x15000000,text)
    c.mem_write(0x82b20,data)
    assert struct.unpack_from(">I",data,0x22ed30-0x2275e0)[0]==base
    def put(p,fmt,*args):c.mem_write(p&0x1fffffff,struct.pack('>'+fmt,*args))
    def get(p,n):return bytes(c.mem_read(p&0x1fffffff,n))
    def reg(i):return c.reg_read(UC_MIPS_REG_0+i)
    def emit(*v):out.extend(struct.pack('<'+'I'*len(v),*[x&0xffffffff for x in v]))
    def words(p,fmt):
        for x in fmt:
            if x!='x':emit(int.from_bytes(get(p,struct.calcsize('>'+x)),'big'))
            p+=struct.calcsize('>'+x)
    out=bytearray();owner=0x80110000;links=0x80111000;ring=0x80112000;first=0x80113000;second=0x80114000
    def call(cpu,pc,size,user):
        nonlocal expired
        a,b,v,e=[reg(i) for i in range(4,8)]
        if pc==0x1516972c:
            assert a==owner;expired=1;return
        emit(pc)
        if pc==0x150d4ae0:
            assert a==owner+16 and v==actor and e==0x80128000
            put(a,'fff',2,6,-1);put(b,'fff',8,11,22);c.reg_write(UC_MIPS_REG_V0,mode)
        elif pc==0x15143e64:
            words(a,'III');c.reg_write(UC_MIPS_REG_F0,0x40880000)
        elif pc==0x1515c0f8:
            assert a==actor;put(b,'I',0x80127000);c.reg_write(UC_MIPS_REG_V0,n//7%2)
        elif pc==0x150d4d58:
            assert a==owner+16 and b in [0x80127000,0x800a5480];emit(b==0x80127000,v,e);words(reg(29)+16,'I')
    for p in [0x1516972c,0x150d4ae0,0x15143e64,0x1515c0f8,0x150d4d58]:
        put(p,'II',0x03e00008,0);c.hook_add(UC_HOOK_CODE,call,begin=p,end=p)
    for n in range(1536):
        c.mem_write(0x110000,bytes(0x6000));expired=0
        slot=n//13%6;actor=0x800cc2d0+slot*812;mode=n%3
        put(actor,'I',int(n%31!=0));put(actor+59,'B',int(n%37!=0));put(actor+64,'ff',-30.5,[2,3,4,6,7][n//17%5])
        put(actor+0x31c,'I',0 if n%19==0 else 0x80115000);put(0x115084,'B',n//23%2)
        put(0xbe728,'I',0x80122000);put(0x122000+slot*4,'I',0x80123000);put(0x123003,'b',[-21,-20,0,20,21][n//11%5])
        put(0xbe9e4,'i',0 if n%29==0 else 1)
        put(links,'IBBxxIIIff',actor,1,n//5%3,0x80128000,first if n&1 else 0,second if n&2 else 0,12,42)
        put(owner+1,'B',5);put(owner+12,'B',201);put(owner+16,'fff',1,2,3)
        put(owner+30,'H',0x12|(n//4%2)*4);put(owner+36,'BB',255,5)
        tail=n//7%5;cnt=[0,2,4][n//8%3]
        put(owner+44,'BBBBB',cnt,(tail+5-cnt)%5,tail,0,13);put(owner+148,'II',ring,links)
        for p in [first,second]:put(p+88,'I',0x97)
        for j,v in [(4,owner),(29,0x801f0000),(31,0x15001000)]:c.reg_write(UC_MIPS_REG_0+j,v)
        c.emu_start(parent if n<768 else base,0x15001000,count=3000)
        assert c.reg_read(UC_MIPS_REG_PC)==0x15001000 and reg(29)==0x801f0000
        result=1-expired if n<768 else reg(2)
        assert result==int(n%31!=0 and n%37!=0)
        emit(result);words(owner+16,'IIIxxH');words(owner+44,'BBB');words(links+5,'B');words(links+20,'II')
        for p in [first,second]:words(p+52,'IIIIII');words(p+88,'I')
        words(second+372,'I');words(ring,'I'*25)
    return out


def exercise(text, data, init):
    words = struct.unpack_from(">109I", text, radial.ENTRY - 0x15000000)
    assert struct.unpack_from(">I", data, 0x2279C4 - 0x2275E0)[0] == radial.ENTRY
    for count, case in enumerate(radial.cases(), 1):
        expected, calls, packet = radial.reference(case)
        m = radial.Oracle(words, case)
        assert radial.run(m) is None and radial.public(m.memory) == expected
        assert m.calls == calls and m.observed == [packet] and m.r[2] == 1
        assert all(m.r[i] == m.initial_gpr[i] for i in (*range(16, 24), 26, 27, 28, 29, 30, 31))
        assert m.f[20:] == m.initial_fpr[20:]
    print(count, "radial cases")
    return trail_trace(text, data)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS, literal_bases={"build/src/game/generated_100810.c.o": "D_800A09EC"})
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    assert exercise(*reference) == exercise(*linked)
    print("456 words, 40 relocations, 1536 trail cases per image")
