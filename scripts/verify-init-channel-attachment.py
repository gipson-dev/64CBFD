"""Check channel attachment with the US allocator, reference repair and bzero."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x1000B3D4
NAME = "func_1000B3D4"
SOURCE = "src/init_B1B0.c"
OBJ = "build/" + SOURCE + ".o"


def replay(code, rom):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10000000, rom[:0x2D4B0])
    cpu.mem_write(ENTRY, code)
    cpu.mem_map(0x20000, 0x70000)
    table, pool, incoming = 0x417B0, 0x419A8, 0x50000
    sp, stop = 0x70000, 0x80000

    def put(addr, value):
        cpu.mem_write(addr, struct.pack(">I", value & 0xFFFFFFFF))

    def get(addr):
        return struct.unpack(">I", cpu.mem_read(addr, 4))[0]

    for states, free, direct in itertools.product(itertools.product(range(6), repeat=3),
                                                   (-1, 0, 11), (False, True)):
        cpu.mem_write(table, bytes(0x800))
        cpu.mem_write(incoming, bytes(0x800))
        cpu.mem_write(sp-512, bytes(540))
        put(incoming+4, 7)
        for i in range(12):
            put(pool+100*i+4, -1 if i == free else 1)
        for i, state in enumerate(states):
            parent = incoming + 0x100 + i*256
            child = parent + 128
            put(table+i*4, parent if state else 0)
            put(parent+4, int(state >= 2))
            if state >= 3:
                put(parent+96, incoming if state == 5 else child)
                put(child+4, 0 if state == 3 else 7)
                put(parent+16, child)
                put(child+16, child)
        saved = [(reg.UC_MIPS_REG_S0+i, 0x12340000+i) for i in range(8)]
        for register, value in saved + [(reg.UC_MIPS_REG_SP, sp), (reg.UC_MIPS_REG_RA, stop),
                                         (reg.UC_MIPS_REG_A0, incoming),
                                         (reg.UC_MIPS_REG_A1, incoming+256 if direct else 0)]:
            cpu.reg_write(register, value)
        cpu.emu_start(ENTRY, stop, count=2000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert all(cpu.reg_read(r) == v for r, v in saved)
        if direct:
            if states[0] == 3:
                assert get(incoming+388) == 0xFFFFFFFF
            assert get(incoming+4) == (0xFFFFFFFF if states[0] == 4 else 7)
            assert get(incoming+256+96) == (incoming+384 if states[0] == 4 else incoming)
        else:
            index = next((i for i, state in enumerate(states) if state in (0, 1, 3)), None)
            if index is None:
                assert get(incoming+4) == 7
                assert all(get(table+4*i) == incoming+256+i*256 for i in range(3))
            elif states[index] == 3:
                parent = incoming+256+index*256
                assert get(parent+96) == incoming and get(parent+16) == parent
                assert get(parent+128) == get(parent+132) == 0xFFFFFFFF
            elif free >= 0:
                slot = pool+100*free
                assert get(table+index*4) & 0x1FFFFFFF == slot
                assert get(slot) == index and get(slot+96) == incoming
            else:
                assert get(incoming+4) == 0xFFFFFFFF
        yield bytes(cpu.mem_read(table, 0x800)) + bytes(cpu.mem_read(incoming, 0x800))


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static struct151 *D_800417B0[3], slots[3], spare;
static struct00 children[3], incoming;
static int fail, calls;
static struct151 *func_1000B2F4(int id) {
    calls++;
    return fail ? NULL : &spare;
}
static void func_1000B294(s32 *owner) {
    calls++;
}
@body
static int run(void) {
    int direct, seed, i, first, state, n, reuse;
    for (direct=0; direct<2; direct++) for (fail=0; fail<2; fail++) {
        for (seed=0; seed<216; seed++) {
            incoming.unk4=7;
            calls=0;
            first=-1;
            reuse=0;
            spare.unk0=-1;
            spare.unk60=NULL;
            n=seed;
            for (i=0; i<3; i++,n/=6) {
                state=n%6;
                D_800417B0[i]=state ? &slots[i] : NULL;
                slots[i].unk4=state>=2;
                slots[i].unk60=state<3 ? NULL : (state==5 ? &incoming : &children[i]);
                children[i].unk0=10+i;
                children[i].unk4=state==3 ? 0 : 7;
                if (first<0 && (state<2 || state==3)) {
                    first=i;
                    reuse=state==3;
                }
            }
            func_1000B3D4(&incoming,direct ? slots : NULL);
            if (direct) {
                if (calls || incoming.unk4!=(seed%6==4 ? -1 : 7)) return 1;
                if (slots[0].unk60!=(seed%6==4 ? children : &incoming)) return 2;
                if (seed%6==3 && children[0].unk4!=-1) return 3;
            } else {
                if (calls!=(first>=0)) return 4;
                if (first<0) continue;
                if (reuse) {
                    if (children[first].unk4!=-1 || children[first].unk0!=-1 ||
                        slots[first].unk60!=&incoming) return 5;
                } else if (fail) {
                    if (incoming.unk4!=-1) return 6;
                } else if (D_800417B0[first]!=&spare || spare.unk0!=first ||
                           spare.unk60!=&incoming) return 7;
            }
        }
    }
    return 0;
}
"""


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OBJ}.compact " in line]
    raw = tmp / "channel.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    target, bindings = payload(GAME / OBJ, NAME)
    assert len(code) == len(target) == 372 and refs == bindings and len(refs) == 4
    before, after = (struct.unpack(">93I", block) for block in (code, target))
    delta = {i: a ^ b for i, (a, b) in enumerate(zip(before, after)) if a != b}
    assert delta == {11: 13 << 16, 14: 13 << 21, 16: 13 << 21}
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [44, 56, 64]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    rom = (GAME / "conker.us.bin").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 372)
    retail = rom[0xB3D4:0xB548]
    assert elf[pos:pos+372] == retail == struct.pack(">93I", *bound_blob(target, bindings, symbols))
    for pc in (0x1000D474, 0x1000DBA0, 0x1000DC74, 0x1000DE00):
        start = elf_slot_offset(elf, pc, 8)
        assert elf[start:start+8] == rom[pc-0x10000000:pc-0x10000000+8]
        assert struct.unpack_from(">I", elf, start)[0] == 0x0C002CF5
    direct = struct.pack(">93I", *bound_blob(code, refs, symbols))
    count = 0
    for expected, actual in zip(replay(retail, rom), replay(direct, rom), strict=True):
        assert expected == actual, count
        count += 1
    assert count == 1296
    print(count, "guest cases passed")
    text = (GAME / SOURCE).read_text()
    start = text.index("void " + NAME + "(struct00 *incoming")
    body = text[start:text.index("\n}", start)+2]
    path, exe = tmp / "driver.c", tmp / "driver"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in ((body, 0), (body.replace("child->unk4 ==", "child->unk4 !="), 1)):
            path.write_text(DRIVER.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == expected
    print("864 native cases and inverted equality control passed per profile")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
