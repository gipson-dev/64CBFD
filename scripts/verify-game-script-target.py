"""Compare script target emission and all three short-circuit probes with retail."""
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_E3C90.c"
ENTRY = 0x150B67E0
BEGIN, END = ENTRY + 94*4, ENTRY + 130*4


def guest(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "script.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, "func_150B67E0")
    assert len(code) == 984 and len(refs) == 40
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    words = bound_blob(code, refs, symbols)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(ENTRY - 0x15000000 + 0x2D4B0)
        retail = struct.unpack(">246I", rom.read(984))
    assert [i for i in range(246) if words[i] != retail[i]] == [94,95,98,100,101,127,128]

    def replay(body):
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
        cpu.mem_map(0x15000000, 0x100000)
        cpu.mem_map(0x88000, 0x1000)
        cpu.mem_map(0x18000, 0x1000)
        cpu.mem_write(ENTRY, struct.pack(">246I", *body))
        traces = []

        def hook(cpu, pc, size, data):
            args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
            if args[0] == 5:
                args += struct.unpack(">4I", cpu.mem_read(0x18010, 16))
            calls.append((pc, args))
            result = 0
            if pc == 0x1509BE40:
                bit = len([1 for addr, _ in calls if addr == pc]) - 1
                result = (mask >> bit) & 1
            for i in (*range(2,16), 24, 25):
                cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xBAD00000 + i)
            cpu.reg_write(reg.UC_MIPS_REG_V0, result)
            cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

        for pc in (0x1509BE40, 0x1509BFB0):
            cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
        for target in (999, 0, 0x9003, 0xFFFFFFFF):
            for mask in range(64):
                calls = []
                cpu.mem_write(0x88710, struct.pack(">I", target))
                cpu.reg_write(reg.UC_MIPS_REG_SP, 0x18000)
                cpu.emu_start(BEGIN, END, count=160)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END
                assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 3
                traces.append(calls)
        return traces

    assert replay(words) == replay(retail)


DRIVER = r"""
#include <ultra64.h>
static s32 D_80088710, bits, count, trace[16];
static s32 func_1509BE40(s32 n, s32 id, s32 op, s32 flags) {
    s32 result = bits & 1;
    bits >>= 1;
    trace[count++] = id;
    return result;
}
static void func_1509BFB0(s32 n, s32 id, s32 op, s32 flags, ...) {
    trace[count++] = n;
}
static int run(void) {
    s32 i, mask, present, pos, j, b;
    for (present = 0; present < 2; present++) for (mask = 0; mask < 64; mask++) {
        D_80088710 = present ? 0x9003 : 999;
        bits = b = mask;
        count = pos = 0;
@window
        if (present && trace[pos++] != 5) return 1;
        for (j = 0; j < 3; j++) {
            if (trace[pos++] != 0x400C+j) return 2;
            if (!(b & 1)) {
                if (trace[pos++] != 0x4014) return 3;
                b >>= 1;
            }
            if ((b & 1) && trace[pos++] != 1) return 4;
            b >>= 1;
        }
        if (pos != count) return 5;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    window = source[source.index("        if (D_80088710 != 999)"):source.index("        if (func_1509BE40(1, 0x4000,")]
    path, exe = tmp / "target.c", tmp / "target"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in ((window, 0), (window.replace("i < 3", "i < 2"), 2)):
            path.write_text(DRIVER.replace("@window", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == expected


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        guest(Path(folder))
        native(Path(folder))
        print("256 guest traces and 128 native cases at each of three optimization levels passed")
