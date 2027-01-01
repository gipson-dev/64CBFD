"""Compare heap release and coalescing in raw IDO, fitted and retail code."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_paired_ground_constructor_match import payload

GAME = ROOT / "conker"
ENTRY, STOP, STACK = 0x10004074, 0x10030000, 0x80180000
HEAP, STRIDE = 0x800E9D10, 64
UNIT = "src/init_3C40.c"
NAME = "func_10004074"


def exercise(code, interrupt, cases):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x40000)
    cpu.mem_write(ENTRY, code)
    calls = []
    hits = []

    def set_mask(uc, pc, length, data):
        old = calls[-1] if calls else 0x1234
        calls.append(uc.reg_read(reg.UC_MIPS_REG_A0))
        uc.reg_write(reg.UC_MIPS_REG_V0, old)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    def check_link(uc, pc, length, data):
        assert uc.reg_read(reg.UC_MIPS_REG_V0) == uc.reg_read(reg.UC_MIPS_REG_V1)
        hits.append(pc)

    cpu.hook_add(UC_HOOK_CODE, set_mask, begin=interrupt, end=interrupt)
    cpu.hook_add(UC_HOOK_CODE, check_link, begin=ENTRY+332, end=ENTRY+332)
    results = []
    for mask, index in cases:
        calls.clear()
        blocks = [HEAP+STRIDE*i for i in range(8)]
        free = [p for i, p in enumerate(blocks) if mask & (1 << i)]
        memory = bytearray(b"\xa5" * (8*STRIDE))
        for i, p in enumerate(blocks):
            size = STRIDE - 12
            if p not in free:
                size |= 0x01000000
            struct.pack_into(">III", memory, i*STRIDE, blocks[i+1] if i<7 else 0,
                             blocks[i-1] if i else 0, size)
            if p in free:
                j = free.index(p)
                struct.pack_into(">II", memory, i*STRIDE+12,
                                 free[j+1] if j+1<len(free) else 0, free[j-1] if j else 0)
        cpu.mem_write(HEAP & 0x1fffffff, bytes(memory))
        head, tail = (free[0], free[-1]) if free else (0, 0)
        cpu.mem_write(0x380B0, struct.pack(">IIII", head, 0, head, tail))
        cpu.mem_write(0x2AC30, struct.pack(">I", STRIDE-12 if free else 0))
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_A0, blocks[index]+12 if index >= 0 else 0)
        cpu.emu_start(ENTRY, STOP, count=1000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        assert calls == ([1, 0x1234] if index >= 0 else [])
        results.append((cpu.mem_read(HEAP & 0x1fffffff, len(memory)),
                        cpu.mem_read(0x380B0, 16), cpu.mem_read(0x2AC30, 4)))
    return results, len(hits)


def verify(raw_object):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    raw, refs = payload(raw_object, NAME)
    fitted, bindings = payload(GAME / ("build/"+UNIT+".o"), NAME)
    assert len(raw) == len(fitted) == 476
    assert raw[300:308].hex() == "5020000700401825"
    assert raw[328:336].hex() == "004018258c62000c"
    changed = [p for p in range(0, 476, 4)
               if raw[p:p+4] != fitted[p:p+4] or refs.get(p) != bindings.get(p)]
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [r for r in csv.DictReader(f) if r["function"] == NAME]
    assert len(rows) == 94 and changed == [int(r["offset"], 0) for r in rows]
    for row, p in zip(rows, changed):
        for code, rel, key in [(raw, refs, "expected"), (fitted, bindings, "replacement")]:
            assert int(row[key], 0) == struct.unpack_from(">I", code, p)[0]
            assert row[key+"_relocations"] == (";".join(":".join(x) for x in rel.get(p, [])) or "-")
    retail = (GAME / "conker.us.bin").read_bytes()[0x4074:0x4250]
    assert struct.pack(">119I", *bound_blob(fitted, bindings, symbols)) == retail
    candidate = struct.pack(">119I", *bound_blob(raw, refs, symbols))
    # Every valid eight-block free pattern, with adjacent frees already coalesced.
    cases = [(0, -1)] + [(mask, i) for mask in range(256) if not mask & (mask << 1)
                         for i in range(8) if not mask & (1 << i)]
    expected, _ = exercise(retail, symbols["osSetIntMask"], cases)
    actual, hits = exercise(candidate, symbols["osSetIntMask"], cases)
    assert actual == expected and hits > 0
    print(len(cases), "heap comparisons and", hits, "predecessor loads passed")


def verify_native():
    from tools.tests.test_init_bitmap_allocator_contract import InitBitmapAllocatorContractTests as Fixture

    # Each mask describes an already coalesced heap. Release each allocated block in turn.
    body = r"""
int mask,i,j,k,cases=0;
struct54 *p,*last;
for(mask=0;mask<256;mask++){
 if(mask & (mask<<1))continue;
 for(i=0;i<8;i++){
  if(mask & (1<<i))continue;
  last=0;D_800380B4=(struct54*)heap;D_800380B8=0;
  D_80038098=(u32)heap+512;D_8002AC30=0;interruptMask=0x1234;
  for(j=0;j<8;j++){
   p=(struct54*)(heap+64*j);
   p->unk4=j?(struct54*)(heap+64*(j-1)):0;
   p->unk0=j<7?(struct54*)(heap+64*(j+1)):0;
   p->unk8=52;
   if(mask&(1<<j)){
    if(last)last->unkC=(s32)p;else D_800380B8=p;
    p->unk10=(s32)last;p->unkC=0;last=p;
   }else p->unk8|=0x01000000;
  }
  D_800380BC=(s32*)last;
  func_10004074(heap+64*i+12);
  if(!valid_lists())return 10;
  k=mask|(1<<i);
  for(j=0,p=D_800380B8;j<8;j++){
   if(!(k&(1<<j)))continue;
   if((u8*)p!=heap+j*64)return 11;
   int size=52;
   while(j<7 && (k&(2<<j))){size+=64;j++;}
   if(p->unk8!=size)return 12;
   p=(struct54*)p->unkC;
  }
  if(p)return 13;
  cases++;
 }
}
func_10004074(0);
return cases!=310;
"""
    try:
        Fixture.setUpClass()
        test = Fixture()
        for opt in ("-O0", "-O2", "-O3"):
            test.flags = [opt if flag == "-O2" else flag for flag in Fixture.flags]
            test.run_case(body)
            print(opt, "310 releases and NULL passed")
    finally:
        Fixture.doClassCleanups()


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    obj = "build/"+UNIT+".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if " -o "+obj+".compact " in line]
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/"free.o"
        subprocess.run(cmd[:-2]+[path, UNIT], cwd=GAME, check=True)
        verify(path)
    verify_native()
