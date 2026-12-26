"""Verify the shared buffer-list append helper and both linked registration paths."""

import random
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SRC = "src/game/generated_1B5CC0.c"
APPEND = 0x15188A58
NODES = 0x40000
BUFFER = 0x50000
OWNER = 0x60000
HEAD = 0x800DF7C8
ALLOC, COUNT, ZERO = 0x10003C40, 0x1502DB20, 0x100226F0
STOP = 0x151FFFF0


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code = sections[".game"][1]
    assert code == rom[0x2D4B0:0x2275E0]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x1F0000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(OWNER + 4, b"\x21")
    calls = []

    def hook(cpu, pc, size, ctx):
        a, b = (cpu.reg_read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1))
        calls.append((pc, a, b if pc != COUNT else None))
        if pc == APPEND:
            return
        if pc == ALLOC:
            result = BUFFER if a == 384 else NODES
        elif pc == COUNT:
            result = 1
        else:
            assert (a, b) == (BUFFER, 384)
            cpu.mem_write(a, bytes(b))
            result = 0
        cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (APPEND, ALLOC, COUNT, ZERO):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    rng = random.Random(APPEND)
    for index, caller in enumerate((0x15188810, 0x1518894C)):
        head = HEAD + 4 * index
        for length in range(32):
            for pc in (APPEND, caller):
                links = rng.sample(range(32, 1024, 32), length)
                before = bytearray(rng.randbytes(1024))
                for i, offset in enumerate(links):
                    struct.pack_into(
                        ">II",
                        before,
                        offset + 12,
                        NODES + links[i + 1] if i + 1 < length else 0,
                        i + 1,
                    )
                heads = [0x12345678, 0x12345678]
                heads[index] = NODES + links[0] if length else 0
                cpu.mem_write(HEAD & 0x1FFFFFFF, struct.pack(">II", *heads))
                cpu.mem_write(NODES, bytes(before))
                cpu.mem_write(BUFFER, b"\x55" * 384)
                args = (NODES, head, 0) if pc == APPEND else (OWNER, 97, 5)
                for i, v in enumerate(args):
                    cpu.reg_write(reg.UC_MIPS_REG_A0 + i, v)
                cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
                cpu.reg_write(reg.UC_MIPS_REG_SP, 0x1FF000)
                calls.clear()
                cpu.emu_start(pc, STOP, count=2000)
                assert (
                    cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
                    and cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x1FF000
                )
                expected = [(APPEND, NODES, head)]
                if pc != APPEND:
                    setup = [(ALLOC, 24 if not index else 20, 1)]
                    if not index:
                        setup.append((COUNT, 0x21, None))
                    expected = setup + [(ALLOC, 384, 1), (ZERO, BUFFER, 384)] + expected
                    saved = before[5]
                    struct.pack_into(
                        ">5BxhIII", before, 0, index, 3, 0, 20, 5, 97, BUFFER, 0, OWNER
                    )
                    # The allocator's retained byte is not initialized by either caller.
                    before[5] = saved
                    if not index:
                        before[20:24] = bytes(4)
                    assert cpu.mem_read(BUFFER, 384) == bytes(384)
                assert calls == expected, (calls, expected)
                if length:
                    struct.pack_into(">I", before, links[-1] + 12, NODES)
                else:
                    heads[index] = NODES
                before[12:16] = bytes(4)
                assert cpu.mem_read(NODES, 1024) == before
                assert cpu.mem_read(HEAD & 0x1FFFFFFF, 8) == struct.pack(">II", *heads)


def native():
    text = (GAME / SRC).read_text()
    node = text[
        text.index("typedef struct ListNode15188A58") : text.index(
            "extern ListNode15188A58"
        )
    ]
    start = text.index("void func_15188A58(ListNode15188A58 *node")
    body = text[start : text.index("\n}", start) + 2]
    program = (
        "#include <ultra64.h>\n"
        + node
        + body
        + """
static int run(void) {
    ListNode15188A58 nodes[33];
    for(int n=0;n<=31;n++){
        ListNode15188A58 *head=n?nodes:0;
        for(int i=0;i<33;i++){
            nodes[i].next=i+1<n?nodes+i+1:0;
            nodes[i].key=i;
        }
        nodes[32].next=nodes;
        func_15188A58(nodes+32,&head);
        if(head!=(n?nodes:nodes+32))return 1;
        for(int i=0;i<33;i++){
            ListNode15188A58 *want=i+1<n?nodes+i+1:i+1==n?nodes+32:0;
            if(nodes[i].next!=want || nodes[i].key!=i)return 2;
        }
    }
    return 0;
}
"""
        + START
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "test"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(
                native_command(opt) + ["-x", "c", "-", "-o", exe],
                input=program,
                text=True,
                cwd=GAME.parent,
                check=True,
            )
            subprocess.run([exe], check=True)


if __name__ == "__main__":
    check_compiler({"build/" + SRC + ".o": [("func_15188A58", 68, 0)]})
    guest()
    native()
    print(
        "64 direct guest, 64 linked registration and 32 native append cases per profile"
    )
