"""Check all three audio pool passes and the two US call windows."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, CALL, STOP = 0x1000E17C, 0x1000DE1C, 0x10020000
POOL, DEFS = 0x800419A8, 0x8002B074
NAME = "func_1000E17C"
SOURCE = "src/init_B1B0.c"
OWNER = "build/" + SOURCE + ".o"


def images(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, sites = payload(fitted, NAME)
    assert len(code) == len(output) == 376 and len(refs) == len(sites) == 15
    assert refs[0x2C] == sites[0x2C] == [("R_MIPS_HI16", "D_80041E58")]
    assert refs[0x30] == sites[0x30] == [("R_MIPS_LO16", "D_80041E58")]
    assert refs[0x38] == sites[0x38] == [("R_MIPS_LO16", "D_800419A8")]
    assert code[108:112] == output[108:112] == bytes.fromhex("56c20006")
    assert code[296:300] == output[296:300] == bytes.fromhex("56c20007")
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = [i for i in range(0, 376, 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != sites.get(i)]
    assert len(rows) == 18 and changes == [int(r["offset"], 0) for r in rows]
    # All three address pairs now issue in retail order. Pass aliases still need binding.
    assert code[0x94:0xA4] == output[0x94:0xA4]
    assert code[0xF8:0x108] == output[0xF8:0x108]
    assert sum(r["expected"] != r["replacement"] for r in rows) == 10
    for pos, row in zip(changes, rows):
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        for key, data, table in (("expected", code, refs), ("replacement", output, sites)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            reloc = ";".join(":".join(pair) for pair in table.get(pos, [])) or "-"
            assert row[key + "_relocations"] == reloc

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY and symbols["func_1000DE1C"] == CALL
    assert symbols["D_800419A8"] == POOL and symbols["D_80041E58"] == POOL + 1200
    assert symbols["D_8002B074"] == DEFS
    for off in (0x4B4D0, 0x4B714):
        at = elf_slot_offset(elf, off + 0x14FD2B50, 8)
        assert elf[at:at+8] == rom[off:off+8]
        assert struct.unpack_from(">I", rom, off)[0] == 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)
    slot = elf_slot_offset(elf, ENTRY, 376)
    retail = rom[0xE17C:0xE2F4]
    assert struct.pack(">94I", *bound_blob(output, sites, symbols)) == elf[slot:slot+376] == retail
    for name in ("D_800419A8_pass2", "D_800419A8_pass3",
                 "D_80041E58_pass2", "D_80041E58_pass3"):
        symbols[name] = symbols[name.split("_pass")[0]]
    return struct.pack(">94I", *bound_blob(code, refs, symbols)), retail


def scenario(seed):
    pool = bytearray(b"\xa5" * 1200)
    definitions = bytearray(13 * 16)
    ids, active, links = [], [], []
    for i in range(12):
        kind = (1, 3, 2, 0x101, 0, 1)[(i + seed) % 6]
        ident = (-1, 0, i+1, i+1, i+1)[(i + seed // 3) % 5]
        slot = -1 if (i + seed // 2) % 3 == 0 else i
        struct.pack_into(">I", definitions, 16*(i+1)+4, kind | ((seed & 15) << 4))
        struct.pack_into(">ii", pool, 100*i, slot, ident)
        ids.append(-1 if ident > 0 and kind in (1, 3) and slot == -1 else ident)
        if kind in (1, 3) and ids[-1] > 0:
            active.append((ident, 4))
        for field in (16, 96):
            target = (i*5 + seed + field) % 13
            struct.pack_into(">I", pool, 100*i+field, 0 if target == 12 else POOL+100*target)
            links.append((i, field, target))
    expected = pool.copy()
    for i, ident in enumerate(ids):
        struct.pack_into(">i", expected, 100*i+4, ident)
    for i, field, target in links:
        if ids[i] > 0 and target != 12 and ids[target] == -1:
            struct.pack_into(">I", expected, 100*i+field, 0)
    return bytes(pool), bytes(definitions), bytes(expected), active


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(CALL, bytes.fromhex("03e0000800000000"))
    seen = set()

    def trace(machine, pc, size, user):
        if pc == CALL:
            assert machine.mem_read(POOL & 0xFFFFFF, 1200) == expected
            calls.append((machine.reg_read(reg.UC_MIPS_REG_A0), machine.reg_read(reg.UC_MIPS_REG_A1)))
        elif ENTRY <= pc < ENTRY + 376:
            seen.add(pc)

    cpu.hook_add(UC_HOOK_CODE, trace)
    for seed in range(120):
        pool, definitions, expected, wanted = scenario(seed)
        calls = []
        cpu.mem_write((POOL & 0xFFFFFF)-4, b"left"+pool+b"tail")
        cpu.mem_write(DEFS & 0xFFFFFF, definitions)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80080000)
        cpu.emu_start(ENTRY, STOP, count=4000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and calls == wanted
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80080000
        assert cpu.mem_read((POOL & 0xFFFFFF)-4, 1208) == b"left"+expected+b"tail"
    assert seen == set(range(ENTRY, ENTRY + 376, 4))
    print("120 guest cases, 94 words exercised")

DRIVER = r"""
#include <ultra64.h>
#include <structs.h>
_Static_assert(sizeof(struct137) == 100, "record stride");
_Static_assert(__builtin_offsetof(struct137, link60) == 96, "tail link");
_Static_assert(__builtin_offsetof(struct137, unk10) == 16, "second link");
_Static_assert(sizeof(struct138) == 16, "definition stride");
struct137 D_800419A8[12];
struct138 D_8002B074[13];
static int calls, error;
void func_1000DE1C(s32 id, s32 mode) {
    struct137 *pool = D_800419A8;
    if (pool[0].link60 || pool[1].unk10 || pool[11].unk4 != -1) error = 1;
    if (mode != 4 || id != ++calls) error = 1;
}
@body
static int run(void) {
    struct137 *pool = D_800419A8;
    for (int flags = 0; flags <= 240; flags += 16) {
        calls = 0;
        for (int i = 0; i < 12; i++) {
            int kind = (i == 0 || i == 11 ? 1 : i == 1 ? 3 : 2) | flags;
            __builtin_memcpy(&D_8002B074[i+1].unk4, &kind, 4);
            pool[i].unk0 = i < 2 ? i : -1;
            pool[i].unk4 = i + 1;
            pool[i].unk10 = pool;
            pool[i].link60 = pool + 1;
        }
        pool[0].link60 = pool + 11;
        pool[1].unk10 = pool + 11;
        func_1000E17C();
        if (error || calls != 2 || pool[2].unk4 != 3 || pool[0].unk10 != pool ||
            pool[1].link60 != pool + 1) return 1;
    }
    return 0;
}
"""


def native(tmp, source, include):
    text = source.read_text()
    start = text.index("/* Audio record cleanup")
    body = text[start:text.index("#undef AUDIO_RECORD_TYPE", start)]
    path, exe = tmp / "pool.c", tmp / "pool"
    for old, new in (("", ""), ("typeThree = 3", "typeThree = 2"),
                     ("entry->link60 = NULL", "entry->unk10 = NULL"),
                     ("entry->unk4, 4", "entry->unk4, 5")):
        assert old in body
        path.write_text(DRIVER.replace("@body", body.replace(old, new)) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt)[:1] + ["-I", include] + native_command(opt)[1:]
                           + ["-mstackrealign", path, "-o", exe], cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(bool(old))
    print("16 flag combinations and three negative controls per native profile")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True).splitlines()
        cmd, = [shlex.split(line) for line in plan if f" -o {OWNER}.compact " in line]
        recipe, = [line for line in plan if line.endswith(" > " + cmd[-1])]
        processed = tmp / "processed.c"
        processed.write_bytes(subprocess.check_output(shlex.split(recipe.split(" > ")[0]), cwd=GAME))
        raw = tmp / "raw.o"
        subprocess.run([*cmd[:-2], raw, processed], cwd=GAME, check=True)
        for stream in images(raw, GAME / OWNER, GAME / "retail_word_patches.us.csv"):
            guest(stream)
        native(tmp, GAME / SOURCE, GAME / "include")
