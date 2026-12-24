"""Check the scene allocator, PI transactions and the code read by func_150AEB9C."""
import itertools
from pathlib import Path
import struct
import sys
import shlex
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_PC, UC_MIPS_REG_RA
from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_V0

ENTRY = 0x15001A08
GET, RELEASE, ALLOCATE = 0x10023720, 0x10023764, 0x10003C40
RETURN = 0x15001C00
STATUS = 0x04600010
ROOT = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(ROOT.parent))
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

CASES = list(itertools.product((0, 1, 5), (0, 0x20000), (0x98CCE31A, 0, 0x98CCE31B),
                               ((0,), (1, 0), (2, 3, 1, 0), (7, 4))))


def compiler():
    owner = "build/src/game_2DF70.c.o"
    plan = subprocess.check_output(["make", "-Bn", owner], cwd=ROOT, text=True)
    assert "--slot-tail func_15001A08=func_15001B08" in plan
    args = shlex.split(next(line for line in plan.splitlines() if "/cc -c " in line))
    assert args[-3:] == ["-o", owner + ".compact", "src/game_2DF70.c"]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        raw = Path(tmp)/"owner.o"
        subprocess.run(args[:-2] + [raw, args[-1]], cwd=ROOT, check=True)
        triangles, refs = payload(raw, "func_15001460")
        assert len(triangles) == 1296 and len(refs) == 16
        assert (triangles, refs) == payload(ROOT / owner, "func_15001460")
        for name, size, relocations in (("func_15002754", 164, 15), ("func_150027F8", 128, 0)):
            code, refs = payload(raw, name)
            assert len(code) == size and len(refs) == relocations
            assert (code, refs) == payload(ROOT / owner, name)
        first, bindings = payload(raw, "func_15001A08")
        tail, extra = payload(raw, "func_15001B08")
        padded, actual = payload(ROOT / owner, "func_15001A08")
        assert len(first) == 256 and len(bindings) == 25
        assert tail == bytes.fromhex("03e0000800000000") and not extra
        assert (first + tail, bindings) == (padded, actual)
    print("324 triangle, 73 partition/count and 64 + 2 allocator words preserved with all 56 relocations")


def guest(code, scene, base, word, polls):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cart = 0x10000D24 | base
    for page in {ENTRY & ~4095, GET & ~4095, ALLOCATE & ~4095, STATUS & ~4095,
                 cart & ~4095, 0, 0x91000, 0xBE000, 0xB0000, 0xDB000, 0x180000}:
        cpu.mem_map(page, 4096)
    cpu.mem_write(ENTRY, code)
    cpu.reg_write(UC_MIPS_REG_SP, 0x80180800)
    cpu.reg_write(UC_MIPS_REG_RA, RETURN)
    size = 0x12340 + scene
    for address, value in ((0xBE9F0, scene), (0x91AF0 + scene * 4, size), (0x308, base)):
        cpu.mem_write(address, struct.pack(">I", value))
    cpu.mem_write(0xB0DCC, b"\x55"*24)
    cpu.mem_write(0xDBE30, b"\x55"*8)
    events = []
    busy = iter(polls)

    def read(machine, access, address, width, value, data):
        if address in (STATUS, cart):
            assert width == 4
            events.append(address)
            machine.mem_write(address, struct.pack(">I", next(busy) if address == STATUS else word))

    def helper(machine, address, width, data):
        if address in (GET, RELEASE, ALLOCATE):
            events.append(address)
            if address == ALLOCATE:
                args = [machine.reg_read(UC_MIPS_REG_A0 + i) for i in range(4)]
                assert args == [size if word == 0x98CCE31A else size * 2, 1, 0, 0]
            for i in (*range(2, 16), 24, 25):
                machine.reg_write(UC_MIPS_REG_V0 + i - 2, 0x55555555)
            if address == ALLOCATE:
                machine.reg_write(UC_MIPS_REG_V0, 0x80123450)
            machine.reg_write(UC_MIPS_REG_PC, machine.reg_read(UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_MEM_READ, read)
    cpu.hook_add(UC_HOOK_CODE, helper)
    cpu.emu_start(ENTRY, RETURN, count=150)
    assert cpu.reg_read(UC_MIPS_REG_PC) == RETURN
    assert cpu.reg_read(UC_MIPS_REG_SP) == 0x80180800
    assert events == [GET] + [STATUS]*len(polls) + [cart, RELEASE, ALLOCATE], events
    assert cpu.mem_read(0xB0DCC, 24) == bytes(8) + b"\x55"*8 + bytes.fromhex("8012345080123450")
    assert cpu.mem_read(0xDBE30, 8) == bytes(8)


def verify(image):
    code = image[0x2EEB8:0x2EFC0]
    assert code == (ROOT / "conker.us.bin").read_bytes()[0x2EEB8:0x2EFC0]
    elf = (ROOT / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 264)
    assert elf[pos:pos+264] == code
    assert code[256:] == bytes.fromhex("03e0000800000000")
    checksum = 0
    for value in struct.unpack(">64I", code[:256]):
        checksum = ((checksum ^ value) << 1) & 0xFFFFFFFF
    assert checksum == 0xB4E42D60
    assert image[0x30D58:0x30D5C] == struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    for case in CASES:
        guest(code, *case)
    print(len(CASES), "guest cases passed")


def native(source):
    start = source.index("void func_15001A08(void) {")
    body = source[start:source.index("\n}", start)+2]
    harness = r"""
#include <ultra64.h>
#undef IO_READ
#define IO_READ(address) read_io((u32)(address) | 0xA0000000U)
static s32 D_80091AF0[6], D_800BE9F0, D_80000308, D_800B0DDC, D_800B0DCC, D_800B0DD0;
static u8 *D_800B0DE0;
static u16 D_800DBE30, D_800DBE32, D_800DBE34, D_800DBE36;
static u32 stage, index, length, statuses[4], expected, cartridge;
static void __osPiGetAccess(void) {
    if (stage != 0) __builtin_trap();
    stage = 1;
}
static u32 read_io(u32 address) {
    if (stage == 1 && address == 0xA4600010U && index < length) {
        u32 status = statuses[index++];
        if (!(status & 3)) stage = 2;
        return status;
    }
    if (stage != 2 || address != (0xB0000D24U | D_80000308)) __builtin_trap();
    stage = 3;
    return cartridge;
}
static void __osPiRelAccess(void) {
    if (stage != 3) __builtin_trap();
    stage = 4;
}
static s32 allocate_memory(s32 size, s32 a, s32 b, s32 c) {
    if (stage != 4 || size != expected || a != 1 || b || c) __builtin_trap();
    stage = 5;
    return 0x71234560;
}
""" + body + r"""
static void check(int scene, int base, u32 word, int count, int a, int b, int c, int d) {
    stage = index = 0;
    length = count;
    statuses[0] = a; statuses[1] = b; statuses[2] = c; statuses[3] = d;
    D_800BE9F0 = scene;
    D_80000308 = base;
    cartridge = word;
    D_80091AF0[scene] = 0x12340 + scene;
    expected = (0x12340 + scene) * (word == 0x98CCE31AU ? 1 : 2);
    D_800B0DDC = D_800B0DCC = D_800B0DD0 = -1;
    D_800B0DE0 = 0;
    D_800DBE30 = D_800DBE32 = D_800DBE34 = D_800DBE36 = 1;
    func_15001A08();
    if (stage != 5 || index != length || D_800B0DDC != 0x71234560 ||
        (u32)D_800B0DE0 != 0x71234560 || D_800B0DCC || D_800B0DD0 ||
        D_800DBE30 || D_800DBE32 || D_800DBE34 || D_800DBE36) __builtin_trap();
}
__attribute__((force_align_arg_pointer)) void _start(void) {
"""
    for scene, base, word, polls in CASES:
        values = (scene, base, word, len(polls), *polls, *([0]*(4-len(polls))))
        harness += "check(" + ",".join(map(str, values)) + ");\n"
    harness += '__asm__ volatile("int $0x80" :: "a"(1), "b"(0));}\n'
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        src, exe = Path(tmp)/"native.c", Path(tmp)/"native"
        src.write_text(harness)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(["gcc", "-m32", opt, "-ffreestanding", "-nostdlib", "-static",
                            "-fno-pie", "-fno-stack-protector", "-Iinclude", "-Iinclude/2.0L",
                            "-Iinclude/2.0L/PR", "-Iinclude/libc", "-D_LANGUAGE_C",
                            "-D_MIPS_SZLONG=32", "-fsanitize=undefined",
                            "-fsanitize-undefined-trap-on-error", src, "-o", exe], cwd=ROOT, check=True)
            subprocess.run([exe], check=True)
            print(opt, len(CASES), "native cases passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    compiler()
    verify((ROOT / "build/conker.us.bin").read_bytes())
    native((ROOT / "src/game_2DF70.c").read_text())
