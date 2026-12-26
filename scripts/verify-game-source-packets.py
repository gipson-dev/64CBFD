"""Compare retail packet calls and linked actor updates with native32 C."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_actor_source_packet_match as actor
from tools.tests import game_effect_debug_submit_oracle as display
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
SRC = GAME / "src/game"


def guest(rom):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
    from unicorn import mips_const as m

    spawn = list(struct.unpack_from(">102I", rom, 0x1CC03C))
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    u.mem_map(0, 0x100000)
    u.mem_map(0x15190000, 0x10000)
    u.mem_write(0x1519ED24, rom[0x1CC1D4:0x1CC234])
    u.mem_write(0x82B20, rom[0x2275E0:0x2575E0])
    u.reg_write(m.UC_MIPS_REG_CP0_STATUS, u.reg_read(m.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    for i in range(128):
        memory = actor.memory_case(i % 3)
        result = actor.ACTOR if i % 2 else 0
        model = actor.SourcePacketOracle(spawn, memory, 65535-i, -i, i, -1,
                                         (i & 2)*4, result, False).run()
        packet = actor.packet_bytes(memory, 65535-i, -i, 0xA5)
        calls = [(actor.screen.CONSTRUCTOR, packet, 3, 255, 0, 4, i, 0xffffffff)]
        if result:
            calls.append((actor.screen.COPY, result + 0x170, actor.SOURCE, 4))
            if actor.word(model.memory, result + 0x170) != actor.SOURCE:
                raise ValueError("Constructor lost the source pointer")
        if model.calls != calls:
            raise ValueError("Constructor packet mismatch")
        values = [float(i + n - 64) for n in range(8)]
        u.mem_write(actor.SOURCE, struct.pack(">8f", *values))
        block = bytearray([0xAC]*0x174)
        struct.pack_into(">I", block, 0x170, actor.SOURCE)
        u.mem_write(actor.ACTOR, bytes(block))
        u.reg_write(m.UC_MIPS_REG_A0, actor.ACTOR)
        u.reg_write(m.UC_MIPS_REG_RA, 0x15190000)
        u.emu_start(0x1519ED24, 0x15190000, count=26)
        scale = struct.unpack(">f", bytes.fromhex("3dcccccd"))[0]
        struct.pack_into(">5f", block, 24, values[6]*scale, values[7]*scale, *values[3:6])
        struct.pack_into(">3f", block, 56, *values[:3])
        if u.mem_read(actor.ACTOR, len(block)) != block or u.reg_read(m.UC_MIPS_REG_V0) != 1:
            raise ValueError("Actor update mismatch")
        for entry, address in [(0x151A0E40, 0x800A8D20), (0x151A0F28, 0x800A8D24)]:
            words = struct.unpack_from(">58I", rom, entry - 0x15000000 + 0x2D4B0)
            symbols = dict(display.SYMS, D_800A8D20=address)
            args = (actor.bits(values[0]), actor.bits(values[1]), actor.bits(values[2]), 2*i+1)
            tone = actor.bits(2.019)
            mem = display.fixture(0, tone, -i, symbols)
            test = display.Oracle(words, mem, args, entry=entry, s=symbols).run()
            if test.calls != [(display.STUB, display.expected(*args, -i, tone))]:
                raise ValueError("Debug packet mismatch")


def native():
    # Include the production owner so the packet types and field layout stay live.
    harness = """
#include "generated_1CBE20.c"
#include "update_source_actor.c"
#include "fixed_debug_packet.c"
#include "alternate_debug_packet.c"
static unsigned int storage[100];
static int failed, calls, seed;
static Source1CBE20 source;
Position1CBE20 D_800A5480 = {3, 4, 12};
void *memcpy(void *d, const void *s, u32 n) {
    u32 i;
    for (i=0; i<n; ++i) ((u8 *)d)[i] = ((const u8 *)s)[i];
    return d;
}
void *func_1513264C(u8 *raw, s32 a, s32 b, struct ExtendedState15F680 *state,
                    s32 count, u8 channel, s32 context) {
    ActorDescriptor1CBE20 *p = (ActorDescriptor1CBE20 *)raw;
    ++calls;
    if (a!=3 || b!=255 || state || count!=4 || channel!=seed || context!=-1 ||
        p->flags!=0x980 || p->resource!=65535-seed || p->lifetime!=-seed ||
        p->field08!=source.width*0.1f || p->field0C!=source.height*0.1f ||
        p->first.x!=3 || p->second.z!=12 || p->position.z!=source.position.z ||
        p->vector.y!=source.vector.y) failed=1;
    return seed%2 ? storage : 0;
}
void func_151A11CC(PARAMETERS) {
    ++calls;
    if (CHECKS) failed=2;
}
static int exercise(void) {
    for (seed=0; seed<128; ++seed) {
        u8 *actor = (u8 *)storage;
        source.position.x=seed-64; source.position.y=seed-63; source.position.z=seed-62;
        source.vector.x=seed-61; source.vector.y=seed-60; source.vector.z=seed-59;
        source.width=seed-58; source.height=seed-57;
        storage[0x170/4]=0;
        func_1519EB8C(&source,65535-seed,-seed,seed,-1);
        if (storage[0x170/4]!=(seed%2 ? (u32)&source : 0)) return 3;
        storage[0x170/4]=(u32)&source;
        if (func_1519ED24(actor)!=1 || *(f32 *)(actor+24)!=source.width*0.1f ||
            *(f32 *)(actor+28)!=source.height*0.1f) return 4;
        for (int j=0; j<3; ++j)
            if (*(f32 *)(actor+32+j*4)!=seed-61+j || *(f32 *)(actor+56+j*4)!=seed-64+j) return 5;
        func_151A0E40(seed-64,seed-63,seed-62,2*seed+1,-seed);
        func_151A0F28(seed-64,seed-63,seed-62,2*seed+1,-seed);
    }
    return calls==384 ? failed : 6;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    __asm__ volatile("int $0x80" : : "a"(1), "b"(exercise()) : "memory");
}
"""
    expected = "seed-64 seed-63 seed-62 163 2.019f 160 75 1055 1270 1 2.019f 135 68 1055 1270 2 1 2.019f 70 66 1055 1270 7 65 4 1 (u32)(2*seed+1) -seed".split()
    params = ", ".join(("f32" if i in (0,1,2,3,4,10,17) else "u32" if i == 26 else "s32")
                       + f" a{i}" for i in range(28))
    checks = " || ".join(f"a{i}!=({v})" for i,v in enumerate(expected))
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / "packets.c"
        exe = src.with_suffix(".out")
        src.write_text(harness.replace("PARAMETERS", params).replace("CHECKS", checks))
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-fno-strict-aliasing", "-ffunction-sections",
                "-Wl,--gc-sections", "-I", SRC, src, "-o", exe], cwd=ROOT, check=True)
            subprocess.run([exe], check=True)


if __name__ == "__main__":
    guest((GAME / "conker.us.bin").read_bytes())
    native()
    print("512 guest calls and 1536 native calls passed")
