"""Compare the three audio channel drains with the US ROM and SDK32 C."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ENTRY, RETURN, SP = 0x1000CEAC, 0x10030000, 0x80080000
NAME = "func_1000CEAC"
SOURCE = GAME / "src/init_B1B0.c"
LEDGER = GAME / "retail_word_patches.us.csv"
TARGET = "build/src/init_B1B0.c.o"


def images(raw, fitted, elf):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1100 and len(refs) == len(bindings) == 37
    with LEDGER.open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = [i for i in range(0, 1100, 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 225 and changes == [int(r["offset"], 0) for r in rows]
    for i, row in zip(changes, rows):
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        for field, buf, links in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[field], 0) == struct.unpack_from(">I", buf, i)[0]
            expected = "|".join(f"{kind}:{name}" for kind, name in links.get(i, [])) or "-"
            assert row[field + "_relocations"] == expected
    symbols = {n: r for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME][1:3] == (ENTRY, 1100)
    addresses = {n: r[1] for n, r in symbols.items()}
    at = elf_slot_offset(elf, ENTRY, 1100)
    rom = (GAME / "conker.us.bin").read_bytes()
    call = elf_slot_offset(elf, 0x1000D918, 8)
    assert elf[call:call+8] == rom[0xD918:0xD920] and rom[0xD918:0xD91C] == bytes.fromhex("0c0033ab")
    retail = rom[0xCEAC:0xD2F8]
    assert retail == elf[at:at+1100] == struct.pack(">275I", *bound_blob(output, bindings, addresses))
    return retail, struct.pack(">275I", *bound_blob(code, refs, addresses)), addresses["osRecvMesg"]


def cases():
    for ch, mode, mask, status in itertools.product(range(3), range(4), (0, 1, 0x8002, 0xFFFF), range(4)):
        for queue in ((), (8,), (0x10,), (0x80000011,), (0xFFFFFF10, 0x211, 8),
                      (0x10010, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17)):
            yield ch, mode, mask, status, queue
    for ch in range(3):
        yield ch, 0, 0, 4, (0x10,)  # null entry


def guest(code, receive):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x40000)
    cpu.mem_map(0x1507E000, 0x1000)
    cpu.mem_write(ENTRY, code)

    def put(addr, *values):
        cpu.mem_write(addr, struct.pack(f">{len(values)}I", *values))

    def read(addr, n=1):
        return struct.unpack(f">{n}I", cpu.mem_read(addr, n*4))

    def service(machine, pc, size, data):
        a, b, c, d = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        if pc == receive:
            assert a == 0x80041E58 + 24*ch and c == 0
            machine.reg_write(reg.UC_MIPS_REG_V0, 0 if queue else 0xFFFFFFFF)
            if queue:
                put(b & 0x1FFFFFFF, queue.pop(0))
        elif pc == 0x1507E7E4:
            assert (a, b, c, d) == (0x800CC2D0, 0x44, 1, 0x12)
            assert read(machine.reg_read(reg.UC_MIPS_REG_SP) - 0x80000000 + 16) == (5,)
            calls.append(3)
        else:
            assert a == ch
            calls.append(1 if pc == 0x10008F58 else 2)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for addr in (receive, 0x1507E7E4, 0x10008F58, 0x100084D8):
        cpu.hook_add(UC_HOOK_CODE, service, begin=addr, end=addr)

    def run(case, fill=0):
        nonlocal ch, queue, calls
        ch, mode, mask, status, messages = case
        queue, calls = list(messages), []
        cpu.mem_write(0x417B0, bytes(0x200))
        cpu.mem_write(0x7FF00, struct.pack(">I", fill)*64)
        put(0x417B0+4*ch, 0 if status == 4 else 0x80060000)
        put(0x60008, 0x80060100, 0x80060200)
        put(0x60030, status & 1)
        cpu.mem_write(0x60015, bytes([status >> 1]))
        put(0x60100, *([mode]*16))
        cpu.mem_write(0x60200, struct.pack(">H", mask)*8)
        put(0x41F04, status & 1)
        put(0xBE9E4, 2)
        put(0x41890+4*ch, 123)
        put(0x418B0+64*ch, *range(16))
        put(0x417C0+64*ch, *([3]*16))
        cpu.reg_write(reg.UC_MIPS_REG_A0, ch)
        cpu.reg_write(reg.UC_MIPS_REG_RA, RETURN)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.emu_start(ENTRY, RETURN, count=15000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == RETURN and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert not queue or status == 4
        return (*(read(base+4*ch)[0] for base in (0x41880, 0x41890, 0x418A0)),
                cpu.mem_read(0x418AC+ch, 1)[0], cpu.mem_read(0x419A0, 1)[0],
                cpu.mem_read(0x60015, 1)[0], sum(v << (2*i) for i, v in enumerate(calls)),
                *read(0x417C0+64*ch, 16), *read(0x418B0+64*ch, 16), *cpu.mem_read(0x41970+16*ch, 16))

    ch, queue, calls = None, [], []
    return run


def native(folder, results):
    source = SOURCE.read_text()
    start = source.index("void func_1000CEAC(s32 channel) {")
    body = source[start:source.index("\n}", start)+2]
    rows = []
    for (ch, mode, mask, status, queue), values in zip(cases(), results, strict=True):
        row = (ch, mode, mask, status, len(queue), *queue, *([0]*(8-len(queue))), *values)
        rows.append("{" + ",".join(map(str, row)) + "}")
    harness = r"""
#include <ultra64.h>
#include "structs.h"
static struct151 entry, *D_800417B0[3];
static OSMesgQueue D_80041E58[3];
static s32 D_800417C0[48], D_800418B0[48], D_80041880[3], D_80041890[3], D_800418A0[3];
static u8 D_80041970[48], D_800418AC[3], D_800419A0;
static s32 D_800BE9E4=2, D_80041F04, modes[16], pos, posCall, count, calls, error, channel;
static u16 masks[8];
static u32 *messages;
static char D_800CC2D0[1];
s32 osRecvMesg(OSMesgQueue *q, OSMesg *msg, s32 flags) {
    error |= q != &D_80041E58[channel] || flags != OS_MESG_NOBLOCK;
    if (pos == count) return -1;
    *msg = (OSMesg)messages[pos++];
    return 0;
}
static void func_10008F58(int c) { error |= c!=channel; calls |= 1 << (2*posCall++); }
static void func_100084D8(int c) { error |= c!=channel; calls |= 2 << (2*posCall++); }
static void func_1507E7E4(char *p,int b,int c,int d,int e) {
    error |= p!=D_800CC2D0 || b!=68 || c!=1 || d!=18 || e!=5;
    calls |= 3 << (2*posCall++);
}
""" + body + "\nstatic u32 data[][68]={\n" + ",\n".join(rows) + r"""
};
void _start(void) {
    unsigned i; int j;
    for(i=0;i<sizeof(data)/sizeof(data[0]);i++){
        u32 *v=data[i], *r=v+13;
        int c=channel=v[0], k=c*16;
        D_800417B0[c]=v[3]==4 ? NULL : &entry;
        entry.unk8=(s32)modes; entry.unkC=(s32)masks;
        entry.unk15=v[3]>>1; entry.unk30=D_80041F04=v[3]&1;
        D_800419A0=D_800418AC[c]=0;
        D_80041880[c]=D_800418A0[c]=0; D_80041890[c]=123;
        for(j=0;j<16;j++){
            modes[j]=v[1]; masks[j&7]=v[2];
            D_800417C0[k+j]=3; D_800418B0[k+j]=j; D_80041970[k+j]=0;
        }
        pos=posCall=calls=0; count=v[4]; messages=v+5;
        func_1000CEAC(c);
        error |= pos!=(v[3]==4?0:count) || (u32)D_80041880[c]!=r[0] || (u32)D_80041890[c]!=r[1] ||
                 (u32)D_800418A0[c]!=r[2] || D_800418AC[c]!=r[3] || D_800419A0!=r[4] ||
                 (u32)entry.unk15!=r[5] || (u32)calls!=r[6];
        for(j=0;j<16;j++)
            error |= (u32)D_800417C0[k+j]!=r[7+j] || (u32)D_800418B0[k+j]!=r[23+j] || D_80041970[k+j]!=r[39+j];
    }
    __asm__ volatile("int $0x80" :: "a"(1), "b"(error));
}
"""
    path, exe = folder / "timers.c", folder / "timers"
    path.write_text(harness)
    for opt in ("-O0", "-O2", "-O3"):
        # Keep the retail unseeded-period warning visible. Native queues below
        # never read the period before a selector 0/1 message.
        subprocess.run([*native_command(opt), "-Wno-error=maybe-uninitialized", path, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)


def verify(folder, raw, fitted):
    retail, direct, receive = images(raw, fitted, (GAME / "build/conker.us.elf").read_bytes())
    reference, compiled = guest(retail, receive), guest(direct, receive)
    results = []
    for case in cases():
        queue = case[4]
        first = next((msg for msg in queue if msg & 16), None)
        assert first is None or (first & 7) < 2
        expected = reference(case)
        assert compiled(case, 77) == expected, case
        if case[4] == (0x80000011,) and case[3] != 4:
            assert expected[0] == 0xFC000000
        results.append(expected)
    # A selector above 1 can consume the period before it is initialized.
    # Demonstrate the dependency in both binaries, outside native C tests.
    for run in (reference, compiled):
        for fill in (11, 99):
            assert run((0, 0, 1, 0, (0x12,)), fill)[7] == fill
    native(folder, results)
    print(len(results), "channel cases per image and native profile, stack dependence confirmed")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {TARGET}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        folder = Path(tmp)
        raw = folder / "channel.o"
        prep, = [line.split(" > ")[0] for line in plan.splitlines()
                 if line.endswith(" > " + cmd[-1])]
        processed = folder / "channel.c"
        processed.write_bytes(subprocess.check_output(shlex.split(prep), cwd=GAME))
        subprocess.run([*cmd[:-2], raw, processed], cwd=GAME, check=True)
        verify(folder, raw, GAME / TARGET)
