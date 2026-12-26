"""Exercise crossing distances and the caller's aliased start and direction fields."""

import itertools
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, CAST, STOP, SP = 0x151C1D5C, 0x15081690, 0x100000, 0x180000
TRACE, SURF, GROUND, POINT, DIST = 0x120000, 0x121000, 0x122000, 0x123000, 0x124000


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sec, _ = read((GAME / "build/conker.us.elf").read_bytes())
    text, data = sec[".game"][1], sec[".game_data"][1]
    rom = (GAME / "conker.us.bin").read_bytes()
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)

    def put(p, fmt, *vals):
        cpu.mem_write(p, struct.pack(">" + fmt, *vals))

    def get(p, n):
        return bytes(cpu.mem_read(p, n))

    def single(f):
        return struct.unpack(">f", struct.pack(">f", f))[0]

    def cast(cpu, pc, size, ctx):
        nonlocal calls
        sp = cpu.reg_read(reg.UC_MIPS_REG_SP)
        origin = struct.pack(
            ">3I", *(cpu.reg_read(reg.UC_MIPS_REG_A1 + i) for i in range(3))
        )
        assert origin == struct.pack(
            ">3f", *((1, 2, 3) if not calls else (calls + 1, 22, 29))
        )
        assert get(sp + 16, 12) == struct.pack(
            ">3f", *((10, 20, -10) if alias and calls else (4, 5, 6))
        )
        assert get(sp + 28, 32) == struct.pack(">If6I", TRACE, 2.5, 0, 1, 1, 3, 77, 88)
        calls += 1
        assert calls <= limit + 1
        put(TRACE + 4, "4f", 2, calls, 20, 30)
        put(TRACE + 44, "6f", 7, 8, 9, 10, 20, -10)
        put(TRACE + 68, "9h", *range(calls, calls + 9))
        put(TRACE + 92, "II", SURF if calls <= limit or not null else 0, 100 + calls)
        put(SURF + 79, "B", flags if calls <= limit else 0)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, cast, begin=CAST, end=CAST)
    count = 0
    for flags, limit, null, alias in itertools.product(
        range(256), [1, 3], [False, True], [False, True]
    ):
        calls = 0
        start = TRACE + 44 if alias else 0x125000
        put(start, "6f", 1, 2, 3, 4, 5, 6)
        cpu.mem_write(GROUND, b"!" * 36)
        cpu.mem_write(POINT, b"!" * 12)
        put(SP + 16, "f9I", 2.5, 0, 1, 1, 3, 77, POINT, DIST, GROUND, 88)
        for i, val in enumerate([0x126000, start, start + 12, TRACE]):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, val)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.emu_start(ENTRY, STOP, count=1200)
        assert (
            cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
            and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        )
        hits = limit if flags & 0x60 == 0x40 else 0
        assert calls == hits + 1
        assert get(TRACE + 44, 12) == struct.pack(
            ">3f", *((7, 8, 9) if alias else (1, 2, 3))
        )
        total = distance = 0
        for i in range(hits):
            distance = single(total + 2)
            total = single(distance + single(0.1))
        assert get(TRACE + 4, 4) == struct.pack(">f", total + 2)
        assert get(DIST, 4) == struct.pack(">f", distance)
        ground = bytearray(b"!" * 36)
        if hits:
            struct.pack_into(">f9h", ground, 0, 20, *range(hits, hits + 9))
            struct.pack_into(">IBB", ground, 24, 100 + hits, 7, 3)
            struct.pack_into(">I", ground, 32, SURF)
        assert get(GROUND, 36) == ground
        assert get(POINT, 12) == (
            struct.pack(">3f", hits, 20, 30) if hits else b"!" * 12
        )
        count += 1
    print(count, "guest traces")


def native():
    s = (GAME / "src/game/generated_1ED0F0.c").read_text()
    decl = s[
        s.index("typedef struct {\n    u8 pad[0x4F];") : s.index(
            "void func_15081690(", s.index("} TraceCrossing151C1D5C;")
        )
    ]
    a = s.index("void func_151C1D5C(", s.index("/* Continue the trace"))
    body = s[a : s.index("\n}", a) + 2]
    code = (
        """
#include <ultra64.h>
#include "structs.h"
typedef struct {s16 values[9];} Triangle151BFE84;
"""
        + decl
        + """
static TraceSurface151C1D5C surface;
static int calls,limit,flags,alias,nullEnd,bad;
void func_15081690(u8*owner,f32 x,f32 y,f32 z,f32 dx,f32 dy,f32 dz,Trace151C1D5C*t,f32 radius,s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){
 if(x!=(calls?calls+1:1)||y!=(calls?22:2)||z!=(calls?29:3)||dx!=(alias&&calls?10:4))bad++;
 if(radius!=2.5f||a||b!=1||c!=1||d!=3||e!=77||f!=88)bad++;
 calls++;
 t->distance=2;
 t->hit=(struct17){calls,20,30};
 t->start=(struct17){7,8,9};
 t->direction=(struct17){10,20,-10};
 t->surface=(calls<=limit||!nullEnd)?&surface:0;
 surface.flags=calls<=limit?flags:0;
 t->metadata=calls+100;
}
"""
        + body
        + """
static int run(void){
 for(flags=0;flags<256;flags++)for(limit=1;limit<=3;limit+=2)
 for(alias=0;alias<2;alias++)for(nullEnd=0;nullEnd<2;nullEnd++){
  Trace151C1D5C t={0};
  TraceCrossing151C1D5C g={0};
  struct17 origin={1,2,3},dir={4,5,6},cross={0};
  t.start=origin;t.direction=dir;
  f32 dist=-1,total=0,prior=0;
  calls=0;
  func_151C1D5C(0,alias?&t.start:&origin,alias?&t.direction:&dir,&t,2.5f,0,1,1,3,77,&cross,&dist,&g,88);
  int n=(flags&96)==64?limit:0;
  for(int i=0;i<n;i++){prior=total+2;total=prior+0.1f;}
  if(bad||calls!=n+1||dist!=prior||t.distance!=total+2||t.start.unk0!=(alias?7:1)||cross.unk0!=n)return 1;
  if(n&&(g.metadata!=100u+n||g.flags!=7||g.state!=3||g.height!=20))return 1;
 }
 return 0;
}
"""
        + START.replace(
            "void _start(void)",
            "__attribute__((force_align_arg_pointer)) void _start(void)",
        )
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "run"

        def run(src, opt):
            subprocess.run(
                native_command(opt) + ["-x", "c", "-", "-o", exe],
                input=src,
                text=True,
                check=True,
            )
            return subprocess.run([exe], timeout=10).returncode

        for opt in ["-O0", "-O2", "-O3"]:
            assert run(code, opt) == 0
        for old, new in [
            ("CROSSING = 0x40", "CROSSING = 0x20"),
            ("total += 0.1f", "total += 0.2f"),
            ("ground->flags = 7", "ground->flags = 6"),
        ]:
            assert body.count(old) == 1 and run(code.replace(old, new), "-O2") == 1
    print("2048 native traces per profile, three controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    guest()
    native()
