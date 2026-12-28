"""Check the pre-NMI thread, its local timer and bounded shutdown paths."""
import csv
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x100052A0
NAME = "func_100052A0"
UNIT = "src/init_50A0.c"


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert "--bss-symbol D_8003BC20" in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "timer.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 712 and code == fitted
    assert sum(r[0][1] == ".bss" for r in refs.values()) == 19
    assert bindings == {i: [(kind, "D_8003BC20" if n == ".bss" else n) for kind, n in row]
                        for i, row in refs.items()}
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert all(row["function"] != NAME for row in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols["D_8003BC20"] == 0x8003BC20
    assert symbols["D_8003B260"] == 0x8003B260
    owner = elf_slot_offset(elf, 0x100050A0, 0x4D0)
    assert elf[owner:owner+0x4D0] == rom[0x50A0:0x5570]
    registration, call_refs = payload(GAME / obj, "func_10005218")
    assert [kind for row in call_refs.values() for kind, name in row if name == NAME] == [
        "R_MIPS_HI16", "R_MIPS_LO16"]
    at = elf_slot_offset(elf, ENTRY, 720)
    assert elf[at:at+720] == rom[0x52A0:0x5570]
    assert list(bound_blob(code, refs, {**symbols, ".bss": 0x8003BC20}, elf_order=True)) == list(
        struct.unpack_from(">178I", rom, 0x52A0))
    return rom[0x52A0:0x5570], {symbols[n]: n for row in bindings.values()
                                 for kind, n in row if kind == "R_MIPS_26"}


def guest(code, calls):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    events = []

    def helper(uc, pc, size, data):
        name = calls[pc]
        args = [uc.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(3)]
        events.append(name)
        if name == "osGetTime":
            tick = next(times)
            clock_sites.append((uc.reg_read(reg.UC_MIPS_REG_RA) - ENTRY)//4 - 2)
            uc.reg_write(reg.UC_MIPS_REG_V0, tick >> 32)
            uc.reg_write(reg.UC_MIPS_REG_V1, tick & 0xFFFFFFFF)
        elif name == "_MakeMotorData":
            assert args == [0x800BE900, 0x800BE760 + args[2]*104, args[2]]
            motors.append(args[2])
        elif name == "osMotorStop":
            assert args[0] == 0x800BE760 + motors[-1]*104
        elif name == "osSetThreadPri":
            assert args[:2] == [0, 11]
        elif name == "osStopThread":
            threads.append(args[0])
        elif name == "osRecvMesg":
            assert args[2] == 1
            queues.append(args[0])

    for addr in calls:
        cpu.mem_write(addr, struct.pack(">II", 0x03E00008, 0))
        cpu.hook_add(UC_HOOK_CODE, helper, begin=addr, end=addr)
    for ready, enabled, pending, mask, start in product(
            range(2), range(2), range(2), range(16), (0, 0x1FFFFF000)):
        times = iter(start + i for i in (0, 2272726, 2272727, 7499999, 7500000))
        events.clear()
        threads, motors, queues, clock_sites = [], [], [], []
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0xF0000)
        cpu.mem_write(0x2BD18, struct.pack(">I", ready))
        cpu.mem_write(0x2AAE4, bytes([enabled]))
        cpu.mem_write(0x84064, bytes([pending]))
        cpu.mem_write(0xBE944, bytes((mask >> i) & 1 for i in range(4)) + bytes([7]*4))
        for address in (0x2AC5C, 0x2AAE0):
            cpu.mem_write(address, bytes(1))
        cpu.mem_write(0x3BC20, bytes([0xAA]*8))
        cpu.emu_start(ENTRY, ENTRY+161*4, count=600)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == ENTRY+161*4
        assert cpu.mem_read(0x3BC20, 8) == struct.pack(">Q", start)
        assert all(cpu.mem_read(i, 1) == bytes([1]) for i in (0x2AC5C, 0x2AAE0))
        assert threads == [0x80035910, 0x80031AE0]
        assert queues == ([0x8003B9D0] if not ready else []) + (
            [0x800BE900] if enabled and not pending else [])
        assert motors == [i for i in range(4) if enabled and mask & (1 << i)]
        assert cpu.mem_read(0xBE948, 4) == bytes(0 if i in motors else 7 for i in range(4))
        assert events.count("osMotorStop") == len(motors)
        assert events[-5:] == ["osGetTime"]*4 + ["osWritebackDCacheAll"]
        assert clock_sites == [30, 81, 100, 120, 139]
        assert next(times, None) is None


def native(tmp):
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(s32 arg0) {")
    body = source[start:source.index("\n}", start)+2]
    header = """
#include <ultra64.h>
#undef osMotorStop
static void *exit_point[5];
static int reads, stops, mask, done, queues;
static u64 base;
static u8 D_8002AC5C, D_8002AAE0, D_8002AAE4, D_80084064, D_800BE944[4], D_800BE948[4];
static s32 D_8002BD18;
static OSThread D_80035910, D_80031AE0;
static OSMesgQueue D_8003B9D0, D_800BE900;
static OSMesg D_800BE990;
static OSPfs D_800BE760[4];
static u64 tick(void) {
    static const u32 delta[] = {0, 2272726, 2272727, 7499999, 7500000};
    if (reads >= 5) __builtin_trap();
    return base + delta[reads++];
}
#define osGetTime() tick()
#define osRecvMesg(q,m,w) ((void)(q), (void)(m), queues++)
#define osStopThread(t) ((void)(t))
#define func_100093CC() ((void)0)
#define __osViInit() ((void)0)
#define osSetThreadPri(t,p) ((void)0)
#define _MakeMotorData(q,p,i) (mask |= 1 << (i))
#define osMotorStop(p) (stops |= 1 << ((p) - D_800BE760))
#define osWritebackDCacheAll() do { done++; __builtin_longjmp(exit_point, 1); } while (0)
"""
    harness = """
static int check(int n) {
    int i, wanted = (n & 16) ? (n & 15) : 0;
    base = (n & 128) ? 0x1FFFFF000ULL : 0;
    D_8002AAE4 = n & 16;
    D_8002BD18 = n & 32;
    D_80084064 = n & 64;
    done = stops = reads = mask = queues = D_8002AC5C = D_8002AAE0 = 0;
    for (i = 0; i < 4; i++) {
        D_800BE944[i] = (n >> i) & 1;
        D_800BE948[i] = 7;
    }
    if (__builtin_setjmp(exit_point) == 0) func_100052A0(0);
    if (reads != 5 || done != 1 || stops != wanted || mask != wanted) return 1;
    if (!D_8002AAE0 || !D_8002AC5C || queues != (!(n & 32) + !!((n & 16) && !(n & 64)))) return 2;
    for (i = 0; i < 4; i++)
        if (D_800BE948[i] != ((wanted & (1 << i)) ? 0 : 7)) return 3;
    return 0;
}
int run(void) {
    for (int n = 0; n < 256; n++) if (check(n)) return 1;
    return 0;
}
"""
    unit = tmp / "shutdown.c"
    exe = tmp / "shutdown"
    for opt, candidate, status in [
        ("-O0", body, 0), ("-O2", body, 0), ("-O3", body, 0),
        ("-O2", body.replace("7500000", "7499999"), 1),
        ("-O2", body.replace("i < 4", "i < 3"), 1),
    ]:
        unit.write_text(header + candidate + harness + START)
        subprocess.run([*native_command(opt), unit, "-o", exe], cwd=GAME.parent, check=True)
        assert subprocess.run([exe], timeout=10).returncode == status


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        guest(*images(Path(folder)))
        native(Path(folder))
    print("178 direct words, 180 linked words, 256 guest cases and 256 per native profile")
