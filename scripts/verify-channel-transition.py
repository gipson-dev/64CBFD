"""Exercise channel transitions and the nine retail call windows."""

import itertools
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command

if not __debug__:
    raise SystemExit("Enable assertions")
check_compiler({"build/src/init_B1B0.c.o": [("func_1000DF68", 236, 2)]})
read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))[
    "read_elf"
]
sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
rom = (GAME / "conker.us.bin").read_bytes()
init = rom[:0x2D4B0]
game = rom[0x2D4B0:0x2275E0]
assert sections[".game"][1] == game
assert sections[".init"][1] == init[0x1000 : 0x1000 + len(sections[".init"][1])]
entry = 0x1000DF68
sites = [
    base + i
    for base, image in [(0x10000000, init), (0x15000000, game)]
    for i in range(0, len(image), 4)
    if image[i : i + 4] == struct.pack(">I", 0xC0037DA)
]
assert sites == [
    0x1000B9C4,
    0x1000B9D4,
    0x1000BFBC,
    0x150003AC,
    0x15000418,
    0x15029FF8,
    0x1502A138,
    0x1509E788,
    0x1509E7A0,
]
u = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
u.mem_map(0, 0x200000)
for addr, data in [(0x10000000, init), (0x15000000, game)]:
    u.mem_map(addr, 0x200000)
    u.mem_write(addr, data)
state = 0x100000


def hook(cpu, pc, *_):
    events.append((pc, cpu.reg_read(reg.UC_MIPS_REG_A0)))
    cpu.reg_write(reg.UC_MIPS_REG_V0, state if present else 0)
    cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))


for pc in (0x1000B1FC, 0x1000CC54):
    u.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
count = 0
for site, handle, current, target, frames in itertools.product(
    [entry, *sites],
    [None, -1, 7],
    [0, 128, 65535],
    [-1, 0, 32768, 65535, 131072],
    [-1, 0, 1, 2, 1024],
):
    present = handle is not None
    expected = bytearray([0xA5] * 100)
    struct.pack_into(">i", expected, 0, handle or 0)
    struct.pack_into(">H", expected, 0x4C, current)
    u.mem_write(state, bytes(expected))
    events = []
    stop = site + 8 if site != entry else 0x10001000
    for r, v in [
        (reg.UC_MIPS_REG_A0, 19),
        (reg.UC_MIPS_REG_A1, target),
        (reg.UC_MIPS_REG_A2, frames),
        (reg.UC_MIPS_REG_T6, target // 8),
        (reg.UC_MIPS_REG_RA, stop),
        (reg.UC_MIPS_REG_SP, 0x180000),
    ]:
        u.reg_write(r, v & 0xFFFFFFFF)
    if site in [sites[0], sites[2], sites[8]]:
        frames = 1
    if site in [sites[1], sites[3], sites[4], sites[7]]:
        frames = 0
    if site in sites[5:7]:
        target = (target // 8) * 8
    u.emu_start(site, stop, count=120)
    assert (
        u.reg_read(reg.UC_MIPS_REG_PC) == stop
        and u.reg_read(reg.UC_MIPS_REG_SP) == 0x180000
    )
    calls = [(0x1000B1FC, 19)]
    if present:
        if frames == 1:
            current = target & 65535
            if handle >= 0:
                calls.append((0x1000CC54, handle))
        step = 512 if frames < 2 else min(32767, abs(current - target) // frames or 2)
        struct.pack_into(">HHH", expected, 0x4C, current, target & 65535, step)
    assert calls == events and expected == u.mem_read(state, 100), (
        hex(site),
        events,
        current,
        target,
        frames,
    )
    count += 1
print(count, "transition cases")
s = (GAME / "src/init_B1B0.c").read_text()
a = s.index("void func_1000DF68(s32 channel")
body = s[a : s.index("\n}", a) + 2]
source = (
    """
#include <ultra64.h>
#include "structs.h"
static struct151 state;
static int calls, present, bad;
struct151 *func_1000B1FC(s32 channel) {
    if(channel!=19) bad++;
    return present ? &state : 0;
}
void func_1000CC54(s32 id) {
    if (id!=7 || state.unk4C!=state.unk4E) bad++;
    calls++;
}
"""
    + body
    + """
static int run(void) {
    int values[]={-1,0,1,128,32768,65535,131072};
    int times[]={-1,0,1,2,3,1024};
    for(int i=0;i<7;i++) for(int j=0;j<7;j++) for(int k=0;k<6;k++)
    for(int mode=0;mode<3;mode++) {
        int current=(u16)values[i], target=values[j], frames=times[k];
        present=mode!=0;
        state.unk0=mode==2?7:-1;
        state.unk4C=current;
        state.unk4E=state.unk50=77;
        calls=0;
        func_1000DF68(19,target,frames);
        int diff=target>current?target-current:current-target;
        int rate=frames<2?512:diff/frames;
        if(!rate) rate=2;
        if(rate>32767) rate=32767;
        if(bad || calls!=(mode==2 && frames==1) ||
           state.unk4C!=(present && frames==1?(u16)target:current) ||
           state.unk4E!=(present?(u16)target:77) ||
           state.unk50!=(present?rate:77)) return 42;
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    __asm__ volatile("int $0x80" : : "a"(1),"b"(run()) : "memory");
}
"""
)
with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
    binary = Path(tmp) / "test"
    for opt in ["-O0", "-O2", "-O3"]:
        for old, new in [
            ("", ""),
            ("FALLBACK_STEP = 2", "FALLBACK_STEP = 1"),
            ("MAX_STEP = 0x7FFF", "MAX_STEP = 32766"),
            ("frames == 1", "frames == 0"),
        ]:
            assert old in body
            subprocess.run(
                native_command(opt) + ["-x", "c", "-", "-o", binary],
                input=source.replace(old, new, 1),
                text=True,
                check=True,
            )
            assert subprocess.run([binary]).returncode == (42 if old else 0)
        print(opt, "882 native cases and three controls")
