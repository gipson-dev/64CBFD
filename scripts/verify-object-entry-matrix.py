"""Verify the object entry matrix callback with modeled rotation and conversion."""
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ENTRY = 0x150F2518
NAME = 'func_150F2518'


def exercise(code, symbols, caller):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    rotate = symbols['func_150A8050']
    convert = symbols['guMtxF2L']
    page_byte = symbols['D_800BE9C0'] & 0x1FFFFFFF
    record, stack, stop = 0x20000, 0x38000, 0x1513B8D8
    cpu.mem_map(record, 0x20000)
    for page in {addr & ~4095 for addr in (ENTRY, rotate, convert, page_byte)}:
        cpu.mem_map(page, 4096)
    cpu.mem_map(0x89000, 4096)
    cpu.mem_write(0x89C40, struct.pack('>I', ENTRY))
    cpu.mem_map(0x1513B000, 4096)
    cpu.mem_write(0x1513B890, caller)
    cpu.mem_write(ENTRY, code)
    for addr in (rotate, convert):
        cpu.mem_write(addr, bytes.fromhex('03e0000800000000'))
    read = cpu.reg_read
    matrix = stack - 0x60 + 0x20

    def helper(cpu, addr, size, data):
        if addr == rotate:
            calls.append(addr)
            assert [read(reg.UC_MIPS_REG_A0+i) for i in range(4)] == [matrix, 0x40400000, 0, 0xC1000000]
            cpu.mem_write(matrix, bytes(range(64)))
            cpu.mem_write(page_byte, bytes([page]))
        elif addr == convert:
            assert calls == [rotate]
            calls.append(addr)
            assert read(reg.UC_MIPS_REG_A0) == matrix
            assert read(reg.UC_MIPS_REG_A1) == record + 0x78 + 64*page
            assert cpu.mem_read(matrix, 64) == bytes(range(48)) + struct.pack('>3f', -4, page, 2) + bytes(range(60, 64))
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0)


    cpu.hook_add(UC_HOOK_CODE, helper)
    for page in range(256):
        offset = (page % 5) * 64
        entry = record + 0xF8 + offset
        cpu.mem_write(record + 0x50, struct.pack('>i', offset))
        cpu.mem_write(entry + 0x18, struct.pack('>5f', -4, page, 2, 3, -8))
        cpu.mem_write(page_byte, bytes([255-page]))
        for r, value in [(reg.UC_MIPS_REG_A0, record), (reg.UC_MIPS_REG_A1, page),
                         (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, stop)]:
            cpu.reg_write(r, value)
        calls = []
        cpu.reg_write(reg.UC_MIPS_REG_S0, record)
        cpu.reg_write(reg.UC_MIPS_REG_V0, 6)
        cpu.reg_write(reg.UC_MIPS_REG_A2, page - 128)
        cpu.emu_start(0x1513B890, stop, count=72)
        assert calls == [rotate, convert]
        assert read(reg.UC_MIPS_REG_PC) == stop and read(reg.UC_MIPS_REG_V0) == 1
        assert read(reg.UC_MIPS_REG_SP) == stack


NATIVE = """
typedef unsigned char u8;
typedef int s32;
typedef float f32;
typedef struct { u8 data[64]; } Mtx;
static u8 D_800BE9C0;
static union { s32 align; u8 data[17000]; } storage;
static int page, stage;
static void func_150A8050(f32 m[4][4], f32 x, f32 y, f32 z) {
    if (!stage && x == 3 && y == 0 && z == -8) stage = 1;
    D_800BE9C0 = page;
    for (int i=0; i<4; i++) for (int j=0; j<4; j++) m[i][j] = i*4+j;
}
static void guMtxF2L(f32 m[4][4], Mtx *out) {
    if (stage != 1 || (u8 *)out != storage.data+120+page*64) return;
    for (int i=0; i<12; i++) if (m[i/4][i%4] != i) return;
    if (m[3][0]==-4 && m[3][1]==page && m[3][2]==2 && m[3][3]==15) stage = 2;
}
BODY
void _start(void) {
    for (page=0; page<256; page++) {
        s32 offset = page%5*64;
        *(s32 *)(storage.data+80) = offset;
        f32 *p = (f32 *)(storage.data+248+offset+24);
        p[0]=-4; p[1]=page; p[2]=2; p[3]=3; p[4]=-8;
        stage = 0;
        D_800BE9C0 = 255-page;
        if (func_150F2518(storage.data, page)!=1 || stage!=2) break;
    }
    __asm__ volatile("int $0x80"::"a"(1),"b"(page!=256):"memory");
    __builtin_unreachable();
}
"""


def verify(owner, raw, elf):
    text, refs = payload(raw, NAME)
    assert len(text) == 136 and len(refs) == 4
    image = elf.read_bytes()
    symbols = {n: s[1] for _, n, s, _ in symbol_rows(image) if n}
    assert symbols[NAME] == ENTRY
    rom = (ROOT/'conker/conker.us.bin').read_bytes()
    at = elf_slot_offset(image, ENTRY, 136)
    code = struct.pack('>34I', *bound_blob(text, refs, symbols))
    assert image[at:at+136] == code == rom[0x11F9C8:0x11F9C8+136]
    slot = elf_slot_offset(image, 0x80089C40, 4)
    assert image[slot:slot+4] == rom[0x22E700:0x22E704] == struct.pack('>I', ENTRY)
    start = 0x1513B890
    off = elf_slot_offset(image, start, 0x48)
    caller = image[off:off+0x48]
    pos = 0x2D4B0 + start - 0x15000000
    assert caller == rom[pos:pos+0x48]
    exercise(code, symbols, caller)
    src = owner.read_text()
    i = src.index('s32 '+NAME+'(u8 *record')
    body = src[i:src.index('\n}', i)+2]
    native = raw.parent/'matrix.c'
    native.write_text(NATIVE.replace('BODY', body))
    exe = native.with_suffix('.elf')
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        str(native), '-o', str(exe)], check=True)
        subprocess.run([str(exe)], timeout=20, check=True)
    print('34 direct words, callback slot 6, 256 guest and 256 native cases per profile passed')


if __name__ == '__main__':
    base = ROOT/'conker'
    unit = 'src/game/generated_11F780.c'
    obj = 'build/' + unit + '.o'
    assert ',func_150F2518,' not in (base/'retail_word_patches.us.csv').read_text()
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=base, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and line.endswith(' -o '+obj+'.compact '+unit)]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        raw = Path(tmp)/'entry.o'
        subprocess.run([*cmd[:-2], str(raw), unit], cwd=base, check=True)
        verify(base/unit, raw, base/'build/conker.us.elf')
