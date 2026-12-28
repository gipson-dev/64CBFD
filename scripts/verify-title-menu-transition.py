"""Compare title transition state and helper order to the retail MIPS body."""
from pathlib import Path
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

GAME = ROOT / "conker"
ENTRY = 0x151DF1BC
ACTOR = 0x800CC2D0 + 3 * 812
HELPERS = [0x15083E90, 0x150ADA20, 0x1001263C, 0x1507BB28, 0x151E3344,
           0x151E7E9C, 0x1000DE1C, 0x1000EA94, 0x15007668, 0x151F2CDC,
           0x1504332C, 0x15042D94]


def guest():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 952)
    rom = (GAME / "conker.us.bin").read_bytes()
    code = rom[0x20C66C:0x20CA24]
    # Title input dispatches page one via this direct JAL.
    caller = 0x151DF058
    call = elf_slot_offset(elf, caller, 4)
    offset = 0x20C66C + caller - ENTRY
    assert elf[call:call+4] == rom[offset:offset+4] == (0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)).to_bytes(4, "big")
    assert code == elf[pos:pos+952]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(ENTRY & ~4095, 8192)
    cpu.mem_write(ENTRY, code)
    for page in {a & ~4095 for a in HELPERS}:
        cpu.mem_map(page, 4096)
    for address in HELPERS:
        cpu.mem_write(address, bytes.fromhex("03e0000800000000"))

    def hook(machine, address, size, data):
        if address not in HELPERS:
            return
        calls.append(HELPERS.index(address) + 1)
        machine.reg_write(reg.UC_MIPS_REG_V0, returns.get(address, 0))

    cpu.hook_add(UC_HOOK_CODE, hook)
    for n in range(512):
        calls = []
        returns = {HELPERS[0]: ACTOR if n & 1 else 0, HELPERS[1]: 5,
                   HELPERS[3]: 0x12340, HELPERS[7]: 42, HELPERS[9]: (n >> 1) & 1}
        cpu.mem_write(0, bytes(0x100000))
        cpu.mem_write(0x8FDD4, bytes.fromhex("80030000"))
        cpu.mem_write(0x30020, bytes([0, 0x3C]))
        cpu.mem_write(0x8FE34, bytes([9 if n & 4 else 21]))
        cpu.mem_write(0x8FEF8, bytes([(n >> 3) & 1]))
        cpu.mem_write(0xE0A94, bytes([255, (0, 32, 33, 255)[n >> 4 & 3],
                                      255 if n & 64 else 1, 7]))
        cpu.mem_write(0xBE9E4, bytes.fromhex("00000001"))
        cpu.mem_write(0xE9D00, ((n >> 7) << 22).to_bytes(4, "big"))
        base = ACTOR & 0xFFFFFF
        cpu.mem_write(base + 0x1FF, bytes([n >> 8]))
        cpu.mem_write(base + 0x21C, b"\xff\xff")
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x70000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x60000)
        cpu.emu_start(ENTRY, 0x60000, count=500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x60000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x70000
        assert len(calls) <= 12
        row = [cpu.mem_read(a, 1)[0] for a in
               (0xE0A95, 0xE0A96, 0x8FEF8, 0xE0A97, 0x30021, 0xBE9EC, 0xC3E78,
                base+0x232, base+0x1FF, base+0x201)]
        for addr, width in [(base+0x218, 4), (base+0x21C, 2), (0xD154C, 4)]:
            row.append(int.from_bytes(cpu.mem_read(addr, width), "big"))
        assert row[-1] in (0, ACTOR)
        row[-1] = int(row[-1] == ACTOR)
        yield row + [len(calls)] + calls


HEADER = """
#include <ultra64.h>
#include "structs.h"
static struct127 D_800CC2D0[4], *D_800D154C;
static u16 buttons[17];
static s8 *D_8008FDD4 = (s8 *)buttons;
static u8 D_800E0A94, D_800E0A95, D_800E0A97, D_8008FE34, D_800BE9EC, D_800C3E78;
static s8 D_8008FEF8, D_800E0A96, D_800E0BE9;
static u32 D_800E9D00;
static s32 D_800BE9E4, n;
static f32 D_8008FDE8;
static u8 D_800AB800[1];
static int calls[16], count;
static void record(int id) { calls[count++] = id; }
static u8 *func_15083E90(u8 id) { record(1); return n & 1 ? (u8 *)&D_800CC2D0[3] : 0; }
static s32 func_150ADA20(void) { record(2); return 5; }
static void func_1001263C(s32 a,s32 b,s32 c) { record(3); }
static s32 func_1507BB28(s32 a,s32 b) { record(4); return 0x12340; }
static void func_151E3344(int a,int b,int c,int d,int e) { record(5); }
static void func_151E7E9C(void) { record(6); }
static void func_1000DE1C(int a,int b) { record(7); }
static u16 func_1000EA94(int a) { record(8); return 42; }
static void func_15007668(void) { record(9); }
static int func_151F2CDC(void) { record(10); return (n >> 1) & 1; }
static void func_1504332C(int a,int b,int c,int d) { record(11); }
static void func_15042D94(int a,int b,int c,u8 *d,int e) { record(12); }
"""

HARNESS = """
static void finish(int rc) {
    __asm__ volatile("int $0x80" :: "a"(1), "b"(rc) : "memory");
    __builtin_unreachable();
}
void _start(void) {
    static const int alpha[] = {0,32,33,255};
    struct127 *actor = &D_800CC2D0[3];
    for (n=0; n<512; n++) {
        int i;
        count = D_800BE9EC = D_800C3E78 = 0;
        D_800D154C = NULL;
        buttons[16] = 0x3C;
        D_8008FE34 = (n & 4) ? 9 : 21;
        D_8008FEF8 = (n >> 3) & 1;
        D_800E0A94 = 255;
        D_800E0A95 = alpha[(n >> 4) & 3];
        D_800E0A96 = (n & 64) ? -1 : 1;
        D_800E0A97 = 7;
        D_800BE9E4 = 1;
        D_800E9D00 = (n >> 7) << 22;
        actor->unk232 = actor->pad201[0] = 0;
        actor->unk1FF = n >> 8;
        actor->unk218 = NULL;
        actor->unk21C = 0xFFFF;
        func_151DF1BC();
        if (D_800D154C && D_800D154C != actor) finish(40);
        int actual[] = {D_800E0A95, (u8)D_800E0A96, D_8008FEF8, D_800E0A97,
                        buttons[16], D_800BE9EC, D_800C3E78, actor->unk232,
                        actor->unk1FF, actor->pad201[0], (u32)actor->unk218,
                        actor->unk21C, D_800D154C == actor, count};
        for (i=0; i<14; i++) if (actual[i] != expected[n][i]) finish(10+i);
        for (i=0; i<count; i++) if (calls[i] != expected[n][14+i]) finish(30);
    }
    finish(0);
}
"""


def main():
    rows = ",\n".join("{" + ",".join(map(str, row)) + "}" for row in guest())
    source = (GAME / "src/game/generated_20AE20.c").read_text()
    start = source.index("void func_151DF1BC(void) {")
    body = source[start:source.index("\n}", start)+2]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        exe = Path(folder) / "transition"
        for opt in ("-O0", "-O2", "-O3"):
            for control in (False, True):
                variant = body.replace("animation = 15;", "animation = 14;") if control else body
                text = HEADER + variant + "\nstatic const int expected[][26] = {" + rows + "};\n" + HARNESS
                subprocess.run([*native_command(opt), "-mstackrealign", "-x", "c", "-", "-o", exe],
                               input=text, cwd=ROOT, text=True, check=True)
                result = subprocess.run([exe], timeout=20)
                assert result.returncode == (17 if control else 0), (opt, control, result.returncode)
            print(opt, "512 title transition cases passed and animation control rejected")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
