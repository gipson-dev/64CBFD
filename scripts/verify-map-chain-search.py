"""Verify the map search and the caller's use of the first matching pointer."""
import itertools
import csv
from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_15105C24"
UNIT = "src/game_131F30.c"
ENTRY = 0x15105C24
CALLER, SUBMIT = 0x1515FBC4, 0x1505D024
COLUMNS, TABLE = 0x800A5770, 0x800DCE50


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "search.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 184 and code == fitted and refs == bindings and len(refs) == 4
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert not any(r["function"] == NAME for r in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: sym[1] for _, name, sym, _ in symbol_rows(elf)}
    assert symbols["D_800A5770"] == COLUMNS and symbols["D_800DCE50"] == TABLE
    blocks = {}
    for pc, start, size in [(ENTRY, 0x1330D4, 188), (CALLER, 0x18D074, 112), (COLUMNS, 0x24A230, 8)]:
        pos = elf_slot_offset(elf, pc, size)
        blocks[pc] = rom[start:start+size]
        assert elf[pos:pos+size] == blocks[pc]
    assert struct.pack(">46I", *bound_blob(code, refs, symbols, elf_order=True)) + bytes(4) == blocks[ENTRY]
    assert struct.unpack(">2I", blocks[COLUMNS]) == (35, 95)
    call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    assert [m.start() for m in re.finditer(re.escape(call), rom) if m.start()%4 == 0] == [0x18D084]
    return blocks


def guest(blocks):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15000000, 0x200000)
    for pc, code in blocks.items():
        cpu.mem_write(pc & 0x1FFFFFFF, code)
    owner, sp, stop = 0x40000, 0x70000, 0x50000
    cpu.mem_write(owner+0x7A, bytes.fromhex("abcd"))
    results, commands = [], []

    def capture(uc, pc, size, user):
        if pc == SUBMIT:
            commands.append(tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)))
            uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))
        else:
            results.append(uc.reg_read(reg.UC_MIPS_REG_V0))

    for pc in (CALLER+24, SUBMIT):
        cpu.hook_add(UC_HOOK_CODE, capture, begin=pc, end=pc)
    count = 0
    # Each list is empty, wrong type, wrong key, head hit, tail hit or detached hit.
    for key in (0, 0x80000000, 0x7FFFFFFF):
        for states in itertools.product(range(6), repeat=4):
            expected, index = 0, 0xFFFFFFFF
            for i, state in enumerate(states):
                slot = 0xDCE50 + (i%2)*416 + (35 if i < 2 else 95)*4
                head = 0x80010000 + i*0x200
                cpu.mem_write(slot, struct.pack(">I", head if state else 0))
                for j in range(2):
                    addr = head + j*256
                    node = bytearray(0x9C)
                    node[19] = 0x2D if state == 1 else 0x2E
                    link = j == 0 and state == 4
                    struct.pack_into(">I", node, 8, head+256 if link else 0)
                    struct.pack_into(">I", node, 40, key ^ int(state == 2 or link))
                    number = 2*i + j
                    if state != 5:
                        struct.pack_into(">I", node, 152, 0x800CC2D0 + number*0x32C)
                    cpu.mem_write(addr & 0x1FFFFFFF, bytes(node))
                if not expected and state >= 3:
                    expected = head + (256 if state == 4 else 0)
                    if state != 5:
                        index = 2*i + int(state == 4)
            results.clear()
            commands.clear()
            for r, x in [(reg.UC_MIPS_REG_A0, owner), (reg.UC_MIPS_REG_A1, key),
                         (reg.UC_MIPS_REG_RA, stop), (reg.UC_MIPS_REG_SP, sp)]:
                cpu.reg_write(r, x)
            cpu.emu_start(CALLER, stop, count=350)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert results == [expected], (states, results, expected)
            assert commands == [(owner, 0x6002E, 0xABCD, index)], (states, commands, index)
            count += 1
    print(count, "caller cases passed")


DRIVER = r"""
#include <ultra64.h>
static s32 D_800A5770[2] = {35, 95};
static u8 D_800DCE50[0x340];
@body
static void *(*volatile search)(s32) = func_15105C24;
static int run(void) {
    static const int keys[] = {0, (-2147483647-1), 2147483647};
    MapChainNode131F30 nodes[8] = {0};
    if (sizeof(nodes[0]) != 44 || __builtin_offsetof(MapChainNode131F30, key) != 40) return 2;
    for (int k = 0; k < 3; k++) for (int code = 0; code < 625; code++) {
        int n = code;
        MapChainNode131F30 *expected = NULL;
        for (int i = 0; i < 4; ++i, n /= 5) {
            int state = n % 5;
            MapChainNode131F30 *head = &nodes[i*2], *entry = state ? head : NULL;
            head->next = state == 4 ? head+1 : NULL;
            head->type = state == 1 ? 0 : 46;
            head->key = keys[k] ^ (state == 2 || state == 4);
            head[1].type = 46;
            head[1].key = keys[k];
            __builtin_memcpy(D_800DCE50 + (i%2)*416 + (i<2 ? 140 : 380), &entry, 4);
            if (!expected && state >= 3) expected = head + (state == 4);
        }
        if (search(keys[k]) != expected) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / UNIT).read_text()
    start = source.index("typedef struct MapChainNode131F30 {")
    body = source[start:source.index("\n}", source.index("void *func_15105C24(", start))+2]
    path, exe = tmp / "search.c", tmp / "search"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, status in [(body, 0), (body.replace("0x2E &&", "0x2D &&"), 1),
                                (body.replace("D_800A5770[group]", "D_800A5770[1-group]"), 1)]:
            path.write_text(DRIVER.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=30).returncode == status
        print(opt, "1875 native cases and two controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        guest(images(tmp))
        native(tmp)
