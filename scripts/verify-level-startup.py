"""Check level startup order, reset writes, callback selection and flag handling."""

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

SRC = "src/game_3B920.c"
ENTRY, CALL, ZERO = 0x1500E470, 0x15007F9C, 0x100226F0
BEFORE = [
    ZERO,
    0x15012720,
    0x15012370,
    0x151EF640,
    0x151732E0,
    0x15004FE0,
    0x150127B0,
    0x1519582C,
    0x15008BE0,
    0x15008B90,
    0x1500E5C0,
]
AFTER = [
    0x1500ABA0,
    0x1500BEC0,
    0x1500AC14,
    0x151872B0,
    0x15178EB0,
    0x15012FE0,
    0x151645C4,
]


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code, data = sections[".game"][1], sections[".game_data"][1]
    assert (code, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x1F0000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, data)
    calls = []
    callbacks = struct.unpack(">III", cpu.mem_read(0x82D90, 12))
    assert callbacks == (0, 0x1500E8C0, 0x15010600)
    resets = {
        0xDD190: b"\xff",
        0xDD198: bytes(24),
        0xDD404: b"\xff\0\0",
        0xE0930: bytes(8),
        0xE0940: bytes(4),
        0x8CD00: bytes(1),
        0x88B60: bytes(1),
        0xBE4E0: bytes(4),
    }

    def hook(cpu, pc, size, ctx):
        calls.append(pc)
        a = cpu.reg_read(reg.UC_MIPS_REG_A0)
        if pc == ZERO:
            assert (a, cpu.reg_read(reg.UC_MIPS_REG_A1)) == (0x800DD198, 24)
            cpu.mem_write(a & 0x1FFFFFFF, bytes(24))
        if pc == 0x15012720:
            for address, value in resets.items():
                assert cpu.mem_read(address, len(value)) == value
        if pc == 0x15012370:
            assert cpu.mem_read(0xE0A10, 1) == bytes([flags])
        if pc == 0x151EF640:
            assert a == 64
        if pc in (0x151732E0, 0x15004FE0, 0x1500ABA0, 0x151872B0):
            assert a == level
        if pc == 0x151645C4:
            assert a == int(flags < 128)
        cpu.reg_write(reg.UC_MIPS_REG_V0, flags if pc == 0x15012720 else 0xDEADBEEF)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0xDEADBEEF)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in BEFORE + AFTER + list(callbacks[1:]):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    cpu.mem_write(0xB0DF0, struct.pack(">I", 0x40000))
    cpu.mem_write(0xD2E4C, struct.pack(">I", 0x50000))
    for selector, callback in enumerate(callbacks):
        cpu.mem_write(0x4000A, bytes([selector]))
        for flags in range(256):
            level = (0, 29, 0x7FFFFFFF, 0xFFFFFFFF)[flags % 4]
            cpu.mem_write(0xBE9F0, struct.pack(">I", level))
            cpu.mem_write(0x50004, bytes([flags]))
            for address, value in resets.items():
                cpu.mem_write(address, b"\x5a" * len(value))
            calls.clear()
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x1FF000)
            cpu.emu_start(CALL, CALL + 16, count=200)
            assert (
                cpu.reg_read(reg.UC_MIPS_REG_PC) == CALL + 16
                and cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x1FF000
            )
            assert calls == BEFORE + ([callback] if callback else []) + AFTER


def native():
    program = (
        (GAME / SRC).read_text()
        + """
static struct104 scene;
static struct102 actor;
struct104 *D_800B0DF0=&scene;
struct102 *D_800D2E4C=&actor;
s8 D_800DD190;
void *D_800DD198[6];
u8 D_800DD404,D_800DD405,D_800DD406,D_8008CD00,D_80088B60,D_800E0A10;
s32 D_800BE4E0,D_800E0934;
s32 (*D_800E0930)(f32*,f32*,f32*);
void (*D_800E0940)(void*,s32);
static int received,chosen,errors;
static void one(void){chosen+=1;}
static void two(void){chosen+=2;}
void (*D_80082D90[])(void)={0,one,two};
void bzero(void *p,int n){while(n)((u8*)p)[--n]=0;}
u8 func_15012720(void){return 213;}
void func_151EF640(u32 n){errors+=n!=64;}
s32 func_15004FE0(s32 n){errors+=n!=29;return 0;}
void func_151645C4(u8 n){received=n;}
"""
    )
    for pc in BEFORE[2:] + AFTER[:-1]:
        if pc in (0x151EF640, 0x15004FE0):
            continue
        args = (
            "(s32 n){errors+=n!=29;}"
            if pc in (0x151732E0, 0x1500ABA0, 0x151872B0)
            else "(void){}"
        )
        program += f"void func_{pc:X}" + args + "\n"
    program += (
        """
static int run(void){
    for(int i=0;i<3;i++)for(int f=0;f<256;f++){
        scene.unkA=i;
        actor.unk4=f;
        chosen=0;received=-1;
        D_800DD198[5]=&scene;
        func_1500E470(29);
        if(errors||chosen!=i||received!=(f<128)||D_800DD198[5]||D_800DD190!=-1||D_800DD404!=255||D_800E0A10!=213)return 1;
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
    check_compiler({"build/" + SRC + ".o": [("func_1500E470", 336, 48)]})
    guest()
    native()
    print("768 linked caller cases and 768 native dispatch cases per profile")
