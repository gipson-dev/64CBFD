"""Check the reference event callback, its dispatcher and native SDK32 behavior."""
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
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / "conker"
UNIT = "src/game/generated_105FC0.c"
NAME = "func_150DA50C"
ENTRY, DISPATCH, RELEASE = 0x150DA50C, 0x15147D1C, 0x1516972C


def verify_image(folder):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = folder / "event.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert (code, refs) == payload(GAME / obj, NAME)
    assert len(code) == 224 and refs == {124: [("R_MIPS_26", "func_1516972C")]}
    with (GAME / "retail_word_patches.us.csv").open() as table:
        assert not any(row["function"] == NAME for row in csv.DictReader(table))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        return elf[offset:offset+size]

    def retail(address, size):
        start = address - 0x15000000 + 0x2D4B0
        result = rom[start:start+size]
        assert result == linked(address, size)
        return result

    bound = bytearray(code)
    struct.pack_into(">I", bound, 124, 0x0C000000 | ((RELEASE >> 2) & 0x03FFFFFF))
    assert bound == retail(ENTRY, len(code))
    assert linked(0x8008A398, 4) == struct.pack(">I", ENTRY)
    return bytes(bound), retail(DISPATCH, 72)


def guest(code, dispatcher):
    owner, state, event, stop = 0x20000, 0x30000, 0x40000, 0x50000
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    for address, body in ((ENTRY, code), (DISPATCH, dispatcher),
                          (RELEASE, bytes.fromhex("03e0000800000000"))):
        cpu.mem_map(address & ~4095, 4096)
        cpu.mem_write(address, body)
    cpu.mem_write(0x8A398, struct.pack(">I", ENTRY))
    calls = []

    def observe(machine, pc, size, user):
        calls.append(machine.reg_read(reg.UC_MIPS_REG_A0))

    cpu.hook_add(UC_HOOK_CODE, observe, begin=RELEASE, end=RELEASE)
    obj = bytearray(160)
    struct.pack_into(">I", obj, 32, 2)
    struct.pack_into(">I", obj, 152, state)
    for start in (ENTRY, DISPATCH):
        for i in range(4096):
            cmd, pattern = divmod(i, 16)
            first = 0x80203040
            second = first if pattern & 1 else 0x91506070
            key = (first, second, 0xAB123456, 0)[pattern >> 2]
            data = struct.pack(">III", first, second, 0x40490FDB)
            original = bytearray([0xCD] * 64)
            struct.pack_into(">I", original, 0, key)
            original[4] = data[4] if pattern & 2 else 0x11
            expected = original.copy()
            match = key == first or original[4] == data[4]
            if cmd == 0x44 and match:
                expected[60:64] = data[8:12]
            if cmd == 0x2D and key in (first, second):
                expected[:4] = data[4:8] if key == first else data[:4]
                expected[4] = data[9 if key == first else 8]
            calls.clear()
            cpu.mem_write(owner, bytes(obj))
            cpu.mem_write(state, bytes(original))
            cpu.mem_write(event, data)
            cpu.reg_write(reg.UC_MIPS_REG_A0, owner)
            cpu.reg_write(reg.UC_MIPS_REG_A1, event)
            cpu.reg_write(reg.UC_MIPS_REG_A2, cmd | 0xABCD0000)
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x70000)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            cpu.emu_start(start, stop, count=160)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x70000
            assert cpu.mem_read(state, 64) == expected, (start, i)
            assert cpu.mem_read(event, 12) == data and cpu.mem_read(owner, 160) == obj
            assert calls == ([owner] if cmd == 0 and match else []), (start, i)
    print("4096 direct and 4096 dispatcher cases passed", flush=True)


def native(folder):
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(u8 *owner,")
    body = source[start:source.index("\n}", start)+2]
    harness = r"""
#include <ultra64.h>
#include "variables.h"
#include "cbfd_function_names.h"
static u32 owner[40], state[16], event[3];
static int calls;
void func_1516972C(struct102 *arg) {
    calls += (void *)arg == (void *)owner ? 1 : 2;
}
@body
static int run(void) {
    u8 *bytes = (u8 *)event;
    owner[38] = (u32)state;
    for (int i = 0; i < 65536; ++i) {
        int cmd = i >> 8;
        event[0] = 0x80203040;
        event[1] = (i & 1) ? event[0] : 0x91506070;
        event[2] = 0x40490FDB + (i & 255);
        u32 key = (i & 4) ? event[(i >> 3) & 1] : 0;
        u8 id = (i & 2) ? bytes[4] : 0x11;
        state[0] = key;
        ((u8 *)state)[4] = id;
        state[15] = 0;
        calls = 0;
        int match = key == event[0] || id == bytes[4];
        handleReferenceEvent((u8 *)owner, (s32)event, cmd);
        if (calls != (cmd == 0 && match)) return 1;
        if (state[15] != (cmd == 0x44 && match ? event[2] : 0)) return 1;
        if (cmd == 0x2D && (key == event[0] || key == event[1])) {
            int other = key == event[0];
            key = event[other];
            id = bytes[8 + other];
        }
        if (key != state[0] || id != ((u8 *)state)[4]) return 1;
    }
    return 0;
}
"""
    controls = (body.replace("event[9]", "event[8]"),
                body.replace("state + 0x3C", "state + 0x38"),
                body.replace("key == *(s32 *)state", "key != *(s32 *)state"))
    assert len(set((body, *controls))) == 4
    path, exe = folder / "event.c", folder / "event"
    for variant in (body, *controls):
        path.write_text(harness.replace("@body", variant) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing",
                                                  path, "-o", exe], cwd=ROOT, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print("65536 native cases and three controls per profile")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as temp:
        guest(*verify_image(Path(temp)))
        native(Path(temp))
