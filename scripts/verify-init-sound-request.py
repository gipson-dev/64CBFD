"""Check Init positional sound allocation, reservation and handle publication."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, END = 0x1000FA64, 0x10020000
TABLE, COUNT = 0x41FE0, 0x42760
LOOKUP, RATIO, PROCESS = 0x15083E0C, 0x10019AB0, 0x10011624
NAME, SOURCE = "func_1000FA64", "src/init_EB00.c"


def images(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "request.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 436 and len(refs) == len(bindings) == 17
    assert code[:4] == bytes.fromhex("27bdffd8")
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, 436, 4) if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 35 and changed == [int(r["offset"], 0) for r in rows]
    for row, i in zip(rows, changed):
        for field, data, rel in [("expected", code, refs), ("replacement", fitted, bindings)]:
            assert int(row[field], 0) == struct.unpack_from(">I", data, i)[0]
            assert row[field+"_relocations"] == (";".join("%s:%s" % p for p in rel.get(i, [])) or "-")
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    at = elf_slot_offset(elf, ENTRY, 436)
    retail = rom[0xFA64:0xFC18]
    assert retail == elf[at:at+436] == struct.pack(">109I", *bound_blob(fitted, bindings, symbols))
    assert struct.unpack_from(">I", rom, 0x10320)[0] == (0x0C000000 | (ENTRY >> 2 & 0x3FFFFFF))
    return retail, struct.pack(">109I", *bound_blob(code, refs, symbols))


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for address, length in [(0, 0x100000), (0x10000000, 0x30000), (0x15083000, 0x1000)]:
        cpu.mem_map(address, length)
    cpu.mem_write(ENTRY, code)

    def hook(machine, pc, size, data):
        args = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        assert machine.reg_read(reg.UC_MIPS_REG_SP) == 0x80080000 - 40
        calls.append(pc)
        if pc == LOOKUP:
            assert args[0] == 0xFE
            machine.reg_write(reg.UC_MIPS_REG_V0, lookup & 0xFFFFFFFF)
        elif pc == RATIO:
            assert args[0] == 0xFFFFFF88
            machine.reg_write(reg.UC_MIPS_REG_V0, 0x3FC00000)
        else:
            assert args == [0x80000000+TABLE, 0x80000000+COUNT, index, index+1]
            assert machine.mem_read(TABLE, len(expected)) == expected
            machine.mem_write(TABLE+48*index+36, bytes.fromhex("abcd"))
            if discard:
                machine.mem_write(COUNT, struct.pack(">I", index))

    for pc in (LOOKUP, RATIO, PROCESS):
        stub = ("44820000" if pc == RATIO else "") + "03e0000800000000"
        cpu.mem_write(pc, bytes.fromhex(stub))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    cases = 0
    for index, flags, callback, lookup, discard in itertools.product(
            (0, 7, 31, 32), (0, 0x40, 0x108, 0x148), (0, 0x1000EE70), (-1, 345), (0, 1)):
        calls = []
        expected = bytearray([0xA5] * (32*48))
        cpu.mem_write(TABLE, bytes(expected))
        cpu.mem_write(COUNT, struct.pack(">I", index))
        cpu.mem_write(0x80010, struct.pack(">8I", 32000, 60000, 500, callback, 0x80060000,
                                           0x10003, flags, 0xFFFFFF88))
        for i, arg in enumerate((0x8123, 0xFFFFFFFE, 22, 0xFFFFFFFB)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, arg)
        cpu.reg_write(reg.UC_MIPS_REG_RA, END)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80080000)
        wanted, result, count = [], 0, index
        if index < 32:
            count += 1
            pos = 48*index
            mask = flags | 0x12 if callback else (flags & 0x108) | 2
            struct.pack_into(">I", expected, pos+16, mask)
            if flags & 0x40:
                wanted.append(LOOKUP)
            if not flags & 0x40 or lookup != -1:
                wanted.extend([RATIO, PROCESS])
                struct.pack_into(">HhhhHhIIIIIhBBHHh", expected, pos, 0x8123, -2,
                                 lookup if flags & 0x40 else 22, -5, 60000, 500, 32000,
                                 mask, callback, 0x80060000, 0x10003, -120, 0, 0, 0, 0, 0)
                struct.pack_into(">f", expected, pos+44, 1.5)
        cpu.emu_start(ENTRY, END, count=150)
        if PROCESS in wanted:
            struct.pack_into(">H", expected, pos+36, 0xABCD)
            if discard:
                count -= 1
            else:
                result = 0xABCD
                struct.pack_into(">I", expected, pos+16, mask | 0x1000)
        assert calls == wanted and cpu.reg_read(reg.UC_MIPS_REG_V0) == result
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END and cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80080000
        assert cpu.mem_read(TABLE, len(expected)) == expected
        assert cpu.mem_read(COUNT, 4) == struct.pack(">I", count)
        cases += 1
    print(cases, "guest cases passed")


DRIVER = r"""
#include <ultra64.h>
@record
static struct15 D_80041FE0[32];
static s32 D_80042760, lookup, discard, error, processed;
static s32 func_15083E0C(u8 x) {
    if (x != 254) error = 1;
    return lookup;
}
f32 alCents2Ratio(s32 cents) {
    if (cents != -120) error = 1;
    return 1.5f;
}
static void func_10011624(struct15 *base, s32 *count, s32 first, s32 end) {
    if (base != D_80041FE0 || count != &D_80042760 || first+1 != end || end != *count) {
        error = 1;
        return;
    }
    processed++;
    base[first].unk24 = 0xABCD;
    if (discard) --*count;
}
@body
static int run(void) {
    int i, j, cb, k, reserved, valid, flags, result, expected;
    int slots[] = {0, 7, 31, 32};
    if (sizeof(struct15) != 48) return 1;
    for (i=0; i<4; ++i) for (j=0; j<4; ++j) for (cb=0; cb<2; ++cb)
    for (k=0; k<2; ++k) for (discard=0; discard<2; ++discard) {
        D_80042760 = slots[i];
        processed = 0;
        flags = (j&1 ? 0x40 : 0) | (j&2 ? 0x108 : 0);
        lookup = k ? 345 : -1;
        reserved = slots[i] < 32;
        valid = reserved && (!(flags & 0x40) || k);
        result = func_1000FA64(0x8123, -2, 22, -5, 32000, 60000, 500, cb, 0, 0x10003, flags, -120);
        if (error || processed != valid || result != (valid && !discard ? 0xABCD : 0)) return 2;
        if (D_80042760 != slots[i]+reserved-(valid && discard)) return 3;
        if (reserved) {
            expected = cb ? flags | 0x12 : (flags & 0x108) | 2;
            if (valid && !discard) expected |= 0x1000;
            if (D_80041FE0[slots[i]].unk10 != expected) return 4;
        }
    }
    return 0;
}
"""


def native(tmp):
    header = (GAME / "include/structs.h").read_text()
    end = header.index("} struct15;") + len("} struct15;")
    record = header[header.rindex("typedef struct {", 0, end):end]
    src = (GAME / SOURCE).read_text()
    start = src.index("u16 " + NAME + "(")
    body = src[start:src.index("\n}", start)+2]
    path, exe = tmp / "request.c", tmp / "request"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in [(body, 0), (body.replace("0x1000;", "0x2000;"), 4),
                                  (body.replace("y == -1", "y == -2"), 2)]:
            path.write_text(DRIVER.replace("@record", record).replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-fno-strict-aliasing", "-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == expected
    print("128 native cases and two negative controls per profile passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        for code in images(tmp):
            guest(code)
        native(tmp)
