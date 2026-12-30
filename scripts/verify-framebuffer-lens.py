"""Compare the complete framebuffer lens output across IDO, retail and SDK32."""

import csv
import shlex
import struct
import subprocess as sp
import sys
import tempfile
from array import array
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn.mips_const import (
    UC_MIPS_REG_A0,
    UC_MIPS_REG_A1,
    UC_MIPS_REG_PC,
    UC_MIPS_REG_RA,
    UC_MIPS_REG_SP,
    UC_MIPS_REG_V0,
)
from verify_ido_slots import GAME as root
from verify_ido_slots import payload

from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command


def verify(d):
    k = "func_151CB110"
    source = root / "src/game/generated_1F4650.c"
    obj = root / "build/src/game/generated_1F4650.c.o"
    rel = obj.relative_to(root)
    plan = sp.check_output(["make", "-Bn", str(rel)], cwd=root, text=True)
    (cmd,) = [shlex.split(line) for line in plan.splitlines() if f" -o {rel}.compact " in line]
    fresh = d / (obj.name + ".compact")
    sp.run([*cmd[:-2], fresh, source.relative_to(root)], cwd=root, check=True)
    raw, fitted = payload(fresh, k), payload(obj, k)
    with (root / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == k]
    assert len(raw[0]) == len(fitted[0]) == 908
    sites = [
        i
        for i in range(0, 908, 4)
        if raw[0][i : i + 4] != fitted[0][i : i + 4] or raw[1].get(i) != fitted[1].get(i)
    ]
    assert len(sites) == 25 and sites == [int(r["offset"], 0) for r in rows]
    for i, row in zip(sites, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for field, (code, refs) in [("expected", raw), ("replacement", fitted)]:
            assert int(row[field], 0) == struct.unpack_from(">I", code, i)[0]
            assert row[field + "_relocations"] == (
                ",".join(":".join(r) for r in refs.get(i, [])) or "-"
            )
    sy = {n: r[1] for _, n, r, _ in symbol_rows((root / "build/conker.us.elf").read_bytes()) if n}
    rom = (root / "conker.us.bin").read_bytes()
    pc = 0x151CB110
    off = pc - 0x15000000 + 0x2D4B0
    # The compact object places the three lens constants at section offset 0xCC.
    sy[".rodata"] = 0x800AAE9C - 0xCC
    sp.run(
        [
            "mips-linux-gnu-objcopy",
            "-O",
            "binary",
            "-j",
            ".rodata",
            str(d / (obj.name + ".compact")),
            str(d / "literals.bin"),
        ],
        check=True,
    )
    assert (d / "literals.bin").read_bytes()[0xCC:0xD8] == bytes.fromhex("3f2b580b3daaaaab3daaaaab")
    codes = [rom[off : off + 908]] + [
        struct.pack(">227I", *bound_blob(*o, sy)) for o in [raw, fitted]
    ]
    assert codes[0] == codes[2] != codes[1]
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    for addr, size in [(0, 0x200000), (0x15000000, 0x200000), (0x10000000, 0x30000)]:
        u.mem_map(addr, size)
    u.mem_write(0x82B20, rom[0x2275E0 : 0x2275E0 + 0x2E2A0])
    # Keep the node, center, stack and framebuffer in disjoint RDRAM ranges.
    node = 0x80020000
    center = 0x80022000
    stack = 0x80060000
    stop = 0x151FF000
    reg = u.reg_read
    setreg = u.reg_write

    def getmem(a, n):
        return bytes(u.mem_read(a & 0x1FFFFFFF, n))

    def put(a, x):
        u.mem_write(a & 0x1FFFFFFF, x)

    frame = 0x80100000
    tile_addr = node + 0x30
    helper = 0x15145A0C
    off = 0x145A0C + 0x2D4B0
    put(helper, rom[off : off + 68])
    table = getmem(0x800A548C, 404)

    # Execute the retail radius helper and intercept only the 48-byte row copies.
    def hook(cpu, at, size, data):
        x, y, z = [reg(UC_MIPS_REG_A0 + i) for i in range(3)]
        assert (x, y, z) == (
            tile_addr + 48 * len(calls),
            frame + 2 * (cx - 12 + (cy - 12 + len(calls)) * stride),
            48,
        )
        calls.append(y)
        put(x, getmem(y, z))
        setreg(UC_MIPS_REG_V0, x)
        setreg(UC_MIPS_REG_PC, reg(UC_MIPS_REG_RA))

    u.hook_add(UC_HOOK_CODE, hook, None, sy["memcpy"], sy["memcpy"])
    initial = u.context_save()
    results = []
    for code in codes:
        put(pc, code)
        u.ctl_remove_cache(pc, pc + 908)
        rows = []
        # Match the native driver's 54 active cases and 42 disabled cases.
        for j in range(96):
            stride = [64, 80, 96][j % 3]
            cx = 18 + j % 26
            cy = 18 + j % 20
            mask = 0 if j < 48 else (j // 6) % 8
            u.context_restore(initial)
            calls = []
            pixels = struct.pack(
                ">" + str(stride * 56) + "H",
                *((i * 31 + j * 99) & 65535 for i in range(stride * 56)),
            )
            put(frame, pixels)
            put(node, bytes(0x500))
            put(node + 0x1C, struct.pack(">4I", center, tile_addr, cx - 12, (cy - 12) * stride))
            put(center + 0x34, struct.pack(">ff", cx + (j % 4) * 0.25, cy + (j % 3) * 0.25))
            put(0x800BE620, struct.pack(">I", stride))
            put(0x800BEAC0, bytes([mask & 1, mask & 2, mask & 4]))
            setreg(UC_MIPS_REG_SP, stack)
            setreg(UC_MIPS_REG_RA, stop)
            setreg(UC_MIPS_REG_A0, node)
            setreg(UC_MIPS_REG_A1, frame)
            u.emu_start(pc, stop, count=100000)
            assert reg(UC_MIPS_REG_SP) == stack and reg(UC_MIPS_REG_PC) == stop
            assert len(calls) == (0 if mask else 24)
            image = getmem(frame, len(pixels))
            tile = getmem(tile_addr, 1152)
            assert (image == pixels) == bool(mask)
            if not mask:
                assert tile == b"".join(pixels[y - frame : y - frame + 48] for y in calls)
            rows.append(image + tile)
        results.append(rows)
    assert results[0] == results[1] == results[2]
    return table, b"".join(results[0])


def compare_native(d, samples, expected):
    v = (root / "src/game/generated_1F4650.c").read_text()
    v = v[v.index("void func_151CB110(") :]
    v = v[: v.index("\n}") + 2]
    table = struct.unpack(">101f", samples)
    test = """
#include <ultra64.h>
typedef void FrameEffectNode1515FDA0;
typedef struct {
    void *owner;
    u8 *center;
    u16 *tile;
    s32 column, rowOffset;
} Lens151CB110;
static u8 D_800BEAC0, D_800BEAC1, D_800BEAC2;
static s32 D_800BE620;
static f32 table[] = {LENS_TABLE};
static f32 func_15145A0C(f32 x, f32 r, f32 inv) { return table[(s32)(x * inv * 100.0f)] * r; }
#define fabsf __builtin_fabsf
static void *memcpy(void *d, const void *s, size_t n) {
    for (size_t i = 0; i < n; i++)
        ((u8 *)d)[i] = ((const u8 *)s)[i];
    return d;
}
/* LENS_BODY */
static u16 frame[96 * 56];
static u8 node[0x500] __attribute__((aligned(8))), center[0x40] __attribute__((aligned(8)));
static void output(void *ptr, int n) {
    __asm__ volatile("int $0x80" : "=a"(n) : "0"(4), "b"(1), "c"(ptr), "d"(n) : "memory");
}
void _start(void) {
    Lens151CB110 *lens = (void *)(node + 24);
    for (int j = 0; j < 96; j++) {
        int stride = 64 + 16 * (j % 3), cx = 18 + j % 26, cy = 18 + j % 20,
            mask = j < 48 ? 0 : (j / 6) % 8;
        for (int i = 0; i < stride * 56; i++)
            frame[i] = i * 31 + j * 99;
        for (int i = 0; i < 0x500; i++)
            node[i] = 0;
        lens->tile = (u16 *)(node + 48);
        lens->center = center;
        lens->column = cx - 12;
        lens->rowOffset = (cy - 12) * stride;
        *(float *)(center + 52) = cx + (j % 4) * 0.25f;
        *(float *)(center + 56) = cy + (j % 3) * 0.25f;
        D_800BE620 = stride;
        D_800BEAC0 = mask & 1;
        D_800BEAC1 = mask & 2;
        D_800BEAC2 = mask & 4;
        func_151CB110(node, frame);
        output(frame, stride * 112);
        output(lens->tile, 1152);
    }
    __asm__ volatile("int $0x80" ::"a"(1), "b"(0));
}
""".replace("LENS_TABLE", ",".join(map(float.hex, table))).replace("/* LENS_BODY */", v)

    for opt in ["-O0", "-O2", "-O3"]:
        exe = d / "verify"
        sp.run(
            native_command(opt)
            + ["-fno-strict-aliasing", "-mstackrealign", "-x", "c", "-", "-o", exe],
            input=test,
            text=True,
            cwd=root.parent,
            check=True,
        )
        pixels = array("H")
        pixels.frombytes(sp.check_output([exe]))
        if sys.byteorder == "little":
            pixels.byteswap()
        assert pixels.tobytes() == expected, opt
        print(opt, len(expected), "bytes matched across 96 lens cases")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        compare_native(folder, *verify(folder))
