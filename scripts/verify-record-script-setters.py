"""Check script commands 20 and 21 against the linked dispatcher and native setters."""

import itertools
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_B3020.c"
FUNCTIONS = [("func_15087FC4", 40, 2), ("func_15087FEC", 64, 2)]
TABLE = 0x40000
STRIDE = 0x84
INITIAL = bytes([0xA5]) * (6 * STRIDE)


def vectors():
    values = [
        -2147483648,
        -16777217,
        -129,
        -1,
        0,
        1,
        127,
        128,
        255,
        256,
        257,
        16777217,
        2147483647,
    ]
    for command, index, value, enabled in itertools.product(
        (20, 21), range(4), values, (True, False)
    ):
        data = bytearray(INITIAL)
        if enabled:
            offset = (index + 1) * STRIDE
            if command == 20:
                struct.pack_into(">f", data, offset + 4, value / 256.0)
            else:
                data[offset + 0x31] = value & 255
        yield command, index, value, enabled, data


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code, data = sections[".game"][1], sections[".game_data"][1]
    assert (code, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, data)
    stop = 0x151FFFF0
    for cmd, index, value, on, want in vectors():
        cpu.mem_write(0x872A0, struct.pack(">I", TABLE + STRIDE if on else 0))
        cpu.mem_write(0x60000, struct.pack(">4i", 0, 0, index, value))
        for pc, args in [
            (0x1509DFC4, (0, cmd, 0x60000)),
            (0x15087FEC if cmd == 20 else 0x15087FC4, (index, value)),
        ]:
            cpu.mem_write(TABLE, INITIAL)
            for i, v in enumerate(args):
                cpu.reg_write(reg.UC_MIPS_REG_A0 + i, v & 0xFFFFFFFF)
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x1FF000)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            cpu.emu_start(pc, stop, count=500)
            assert (
                cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
                and cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x1FF000
            )
            if pc == 0x1509DFC4:
                assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 0
            assert cpu.mem_read(TABLE, len(want)) == want, (
                cmd,
                index,
                value,
                on,
                hex(pc),
            )


def native():
    src = (GAME / OWNER).read_text()
    program = "#include <ultra64.h>\nu8 *D_800872A0;\n"
    for key, _, _ in FUNCTIONS:
        start = src.index("void " + key + "(")
        program += src[start : src.index("\n}", start) + 2] + "\n"
    rows = []
    for cmd, index, value, on, want in vectors():
        offset = (index + 1) * STRIDE + (4 if cmd == 20 else 0x31)
        bits = int.from_bytes(want[offset : offset + (4 if cmd == 20 else 1)], "big")
        rows.append(
            "{%d,%d,0x%08xu,%d,0x%08xu}" % (cmd, index, value & 0xFFFFFFFF, on, bits)
        )
    program += (
        """
static struct {s32 cmd,index;u32 value,on,bits;} cases[]={
"""
        + ",\n".join(rows)
        + """
};
static int run(void) {
    f32 storage[198];
    u8 *bytes=(u8 *)storage;
    for(unsigned i=0;i<sizeof(cases)/sizeof(cases[0]);i++){
        for(unsigned j=0;j<sizeof(storage);j++)bytes[j]=0xa5;
        D_800872A0=cases[i].on?bytes+132:0;
        int target=cases[i].cmd==20;
        if(target)func_15087FEC(cases[i].index,(s32)cases[i].value);
        else func_15087FC4(cases[i].index,(s32)cases[i].value);
        unsigned off=(cases[i].index+1)*132+(target?4:0x31);
        for(unsigned j=0;j<sizeof(storage);j++){
            u8 want=0xa5;
            if(j>=off && j<off+(target?4:1)) want=(u8)(cases[i].bits>>((j-off)*8));
            if(bytes[j]!=want)return 1;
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
    check_compiler({"build/" + OWNER + ".o": FUNCTIONS})
    guest()
    native()
    print(
        len(list(vectors())), "cases per direct guest, script guest and native profile"
    )
