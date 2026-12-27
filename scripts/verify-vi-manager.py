"""Verify the VI manager's compiler output, static binding and event loop."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.pad_generated_object import parse_object
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ENTRY = 0x10003658
BASE = "D_80037E30"
SOURCE = "src/game/generated_vimgr.c"


def images(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "vi.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, "viMgrMain")
    fitted, bindings = payload(GAME / obj, "viMgrMain")
    assert code == fitted and len(code) == 404
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(r["function"] == "viMgrMain" for r in csv.DictReader(stream))
    sites = {i for i, rel in refs.items() if any(n == ".bss" for _, n in rel)}
    assert sites == {56, 68, 76, 80, 172, 176, 180, 196, 244, 248}
    for i in sites:
        assert code[i+2:i+4] == bytes(2)
    assert bindings == {i: [(r, BASE if n == ".bss" else n) for r, n in rel]
                        for i, rel in refs.items()}
    assert parse_object(raw, bss_symbol=BASE)[0] == parse_object(raw)[0]
    for invalid in ("", "D_80037E30+4", ".bss"):
        try:
            parse_object(raw, bss_symbol=invalid)
        except ValueError as error:
            assert "invalid .bss section binding" in str(error)
        else:
            raise AssertionError(invalid)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[BASE] == 0x80037E30 and symbols["viMgrMain"] == ENTRY
    symbols[".bss"] = symbols[BASE]
    bound = struct.pack(">101I", *bound_blob(code, refs, symbols))
    at = elf_slot_offset(elf, ENTRY, len(code))
    assert bound == elf[at:at+404] == (GAME / "conker.us.bin").read_bytes()[0x3658:0x37EC]
    return bound, symbols


def guest(code, symbols, period, queue):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80300000)
    cpu.reg_write(reg.UC_MIPS_REG_A0, 0x80100000)

    def put(addr, value, size=4):
        cpu.mem_write(addr & 0x1fffffff, value.to_bytes(size, "big"))

    def read(name, size=4):
        return int.from_bytes(cpu.mem_read(symbols[name] & 0x1fffffff, size), "big")

    put(0x10000C, 0x80100300)
    put(0x100102, period, 2)
    put(0x100110, queue)
    put(0x100114, 77)
    put(symbols["__osBaseCounter"], 0xfffffff0)
    put(symbols["__osCurrentTime"], 0xfffffff8, 8)
    events = iter([14, 13, 99, 13, 13, 14, 13])
    trace = []
    helpers = {symbols[n]: n for n in ("osPiGetDeviceType", "osRecvMesg", "osSendMesg",
               "__osViSwapContext", "osGetCount", "__osTimerInterrupt")}
    for addr in helpers:
        cpu.mem_write(addr, bytes.fromhex("03e0000800000000"))

    def hook(uc, pc, size, data):
        name = helpers.get(pc)
        if not name:
            return
        trace.append(name)
        args = [uc.reg_read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2)]
        result = 0
        if name == "osPiGetDeviceType":
            result = 0x80100100
        elif name == "osRecvMesg":
            assert args[0] == 0x80100300 and args[2] == 1
            event = next(events, None)
            if event is None:
                uc.emu_stop()
                return
            put(args[1], 0x80100200)
            put(0x100200, event, 2)
        elif name == "osSendMesg":
            assert args == [queue, 77, 0]
        elif name == "osGetCount":
            result = trace.count(name) * 16
        uc.reg_write(reg.UC_MIPS_REG_V0, result)

    cpu.hook_add(UC_HOOK_CODE, hook)
    cpu.emu_start(ENTRY, 0, count=2000)
    assert trace.count("osRecvMesg") == 8 and trace.count("__osTimerInterrupt") == 2
    assert trace.count("__osViSwapContext") == trace.count("osGetCount") == 4
    expirations = 4 // period if period else 1
    assert trace.count("osSendMesg") == (expirations if queue else 0)
    assert trace.count("osPiGetDeviceType") == 1 + expirations
    assert read(BASE, 2) == ((-3) & 65535 if not period else period - 4 % period)
    assert read("__osViIntrCount") == 4 and read("__osBaseCounter") == 64
    assert read("__osCurrentTime", 8) == 0x100000048


def native(tmp):
    source = (GAME / SOURCE).read_text()
    body = source[source.index("void viMgrMain(void *arg) {"):]
    driver = source[:source.index("void osCreateViManager(")] + """
OSTime __osCurrentTime = 0xfffffff8;
u32 __osBaseCounter = 0xfffffff0, __osViIntrCount;
static int swaps, timers, sends, reads, ticks, contexts;
static __OSViContext context;
static OSIoMesg event;
static OSMesgQueue input, output;
static OSDevMgr manager;
s32 osPiGetDeviceType(void) { contexts++; return (s32)&context; }
void __osViSwapContext(void) { swaps++; }
void __osTimerInterrupt(void) { timers++; }
u32 osGetCount(void) { return 16 * ++ticks; }
s32 osSendMesg(OSMesgQueue *q, OSMesg msg, s32 mode) {
    sends += q == &output && msg == (OSMesg)77 && !mode ? 1 : 100;
    return 0;
}
s32 osRecvMesg(OSMesgQueue *q, OSMesg *msg, s32 mode) {
    static u16 events[] = {14, 13, 99, 13, 13, 14, 13};
    if (reads == 7) {
        int failed = swaps != 4 || timers != 2 || sends != 2 || contexts != 3 ||
            ticks != 4 || __osViIntrCount != 4 || __osBaseCounter != 64 ||
            __osCurrentTime != 0x100000048ULL;
        __asm__ volatile(".byte 0xcd,0x80" : : "a"(1), "b"(failed) : "memory");
        __builtin_unreachable();
    }
    if (q != &input || mode != OS_MESG_BLOCK) timers += 100;
    event.hdr.type = events[reads++];
    *msg = &event;
    return 0;
}
void _start(void) {
    manager.evtQueue = &input;
    context.retraceCount = 2;
    context.msgq = &output;
    context.msg = (OSMesg)77;
    viMgrMain(&manager);
}
"""
    path, exe = tmp / "test.c", tmp / "test"
    includes = ["-Iconker/src/" + d for d in ("game", "libultra/os", "libultra/io", "libultra/audio")]
    for variant in (body, body.replace("retrace--", "retrace++"),
                    body.replace("__osTimerInterrupt();", "(void)0;")):
        path.write_text(driver + variant)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + includes + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != body)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        code, symbols = images(tmp)
        for period in (0, 1, 2, 3, 5, 65535):
            for queue in (0, 0x80100400):
                guest(code, symbols, period, queue)
        native(tmp)
        print("viMgrMain: 101 words, 10 BSS references, 12 guest traces, three native profiles and two controls")
