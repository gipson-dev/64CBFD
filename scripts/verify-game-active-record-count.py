"""Check the active record count, including the HI16 carry across the table."""
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_PROT_READ
from unicorn.mips_const import UC_MIPS_REG_SP

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob

OBJ = 'build/src/game/generated_C9EC0.c.o'
NAME = 'func_1509CB68'
BASE = 0x80087430
CALL = 0x1503FBA8


def guest():
    check_compiler({OBJ: [(NAME, 108, 4)]})
    code, refs = payload(GAME / OBJ, NAME)
    assert list(refs) == [0, 16, 4, 12]
    linked = struct.pack('>27I', *bound_blob(code, refs, elf_order=True))
    assert linked[:8] == bytes.fromhex('3c048008 3c028009')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    for address, offset, size in [(0x1509CB68, 0xCA018, 108), (CALL, 0x6D058, 12)]:
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
    assert linked == rom[0xCA018:0xCA084]
    uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    uc.mem_map(0x15000000, 0x100000)
    uc.mem_map(0x80000, 0x20000)
    uc.mem_write(CALL, rom[0x6D058:0x6D064])
    uc.mem_write(0x1509CB68, linked)
    uc.reg_write(UC_MIPS_REG_SP, 0x80090000)
    uc.mem_protect(0x87000, 0x2000, UC_PROT_READ)
    masks = [0, (1 << 204)-1, int('10'*102, 2)] + [1 << i for i in range(204)]
    for mask in masks:
        table = b''.join(struct.pack('>i', (-1 if i % 2 else 7) if mask >> i & 1 else 0)
                         + b'X'*16 for i in range(204))
        uc.mem_write(BASE & 0x1fffffff, table)
        # Run through KSEG0 so the retail JAL and return retain their relative placement.
        uc.mem_write(0x900c4, b'XXXX')
        uc.emu_start(CALL | 0x80000000, (CALL+12) | 0x80000000, timeout=100000)
        assert uc.mem_read(0x87430, len(table)) == table
        assert int.from_bytes(uc.mem_read(0x900c4, 4), 'big') == bin(mask).count('1')
    print('Guest caller cases', len(masks))


def native():
    src = (GAME / 'src/game/generated_C9EC0.c').read_text()
    body = src[src.index('s32 func_1509CB68(void) {'):].split('\n}', 1)[0] + '\n}'
    record = src[src.index('typedef struct {\n    s32 field0;'):].split('} GeneratedC9EC0Entry;', 1)[0]
    test = """typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
""" + record + """} GeneratedC9EC0Entry;
GeneratedC9EC0Entry D_80087430[204];
""" + body + """
int main(void) {
    unsigned seed = 1;
    for (int n = 0; n < 4096; n++) {
        int expected = 0;
        for (int i = 0; i < 204; i++) {
            seed = 1664525u * seed + 1013904223u;
            int active = n < 204 ? n == i : (seed >> 24) < (n & 255);
            D_80087430[i].field0 = active ? (i & 1 ? -9 : 1) : 0;
            expected += active;
        }
        if (func_1509CB68() != expected) return 1;
    }
    return 0;
}
"""
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        exe = Path(tmp) / 'test'
        for opt in ['-O0', '-O2', '-O3']:
            subprocess.run(['gcc', opt, '-fsanitize=undefined', '-fno-sanitize-recover=all',
                            '-x', 'c', '-', '-o', exe], input=test, text=True, check=True)
            subprocess.run([exe], check=True)
    print('Native 4096 cases per profile')


if __name__ == '__main__':
    guest()
    native()
