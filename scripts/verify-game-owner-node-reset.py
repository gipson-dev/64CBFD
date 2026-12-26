"""Check the owner reset and its three-entry callback dispatcher."""
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn.mips_const import UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_SP

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = 'build/src/game/generated_188F90.c.o'
NAME = 'func_1515C158'


def guest():
    check_compiler({OBJ: [(NAME, 72, 4)]})
    code, refs = payload(GAME / OBJ, NAME)
    assert list(refs) == [0, 12, 4, 8]
    linked = struct.pack('>18I', *bound_blob(code, refs, elf_order=True))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert linked == rom[0x189608:0x189650]
    uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    uc.mem_map(0x15100000, 0x100000)
    uc.mem_map(0x80000, 0x80000)
    for addr, offset, size in [(0x1516706C, 0x19451C, 84), (0x1515C158, 0x189608, 72)]:
        pos = elf_slot_offset(elf, addr, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
        uc.mem_write(addr, rom[offset:offset+size])
    table = rom[0x231624:0x231630]
    first, reset, last = struct.unpack('>III', table)
    assert (first, reset, last) == (0x15164EE4, 0x1515C158, 0x151787A4)
    uc.mem_write(0x8CB64, table)
    # Bound the two unrelated callbacks to a return instruction and its delay slot.
    for addr in (first, last):
        uc.mem_write(addr, bytes.fromhex('03e00008 00000000'))
    for mask in range(256):
        owners = bytearray([0x55]*0x340)
        nodes = bytearray([0xA5]*0x900)
        for i in range(2):
            head = 0
            for j in reversed(range(i*4, i*4+4)):
                if mask & (1 << j):
                    struct.pack_into('>I', nodes, j*256+8, head)
                    head = 0x80090000 + j*256
            struct.pack_into('>I', owners, i*0x1A0+0xC8, head)
            struct.pack_into('>I', owners, i*0x1A0+0x140, 0x80090800)
        struct.pack_into('>I', nodes, 0x808, 0)
        uc.mem_write(0xDCE50, bytes(owners))
        uc.mem_write(0x90000, bytes(nodes))
        for j in range(8):
            if mask & (1 << j):
                struct.pack_into('>ii', nodes, j*256+0x44, 0, -1)
        uc.reg_write(UC_MIPS_REG_SP, 0x800F0000)
        uc.reg_write(UC_MIPS_REG_RA, 0x151F0000)
        uc.emu_start(0x1516706C, 0x151F0000, timeout=100000)
        assert uc.reg_read(UC_MIPS_REG_PC) == 0x151F0000
        assert uc.reg_read(UC_MIPS_REG_SP) == 0x800F0000
        assert uc.mem_read(0xDCE50, len(owners)) == owners
        assert uc.mem_read(0x90000, len(nodes)) == nodes
    print('Guest dispatcher cases', 256)


def native():
    src = (GAME / 'src/game/generated_188F90.c').read_text()
    types = src[src.index('typedef struct ResetNode'):src.index('extern ResetRow')]
    body = src[src.index('void func_1515C158(void) {'):].split('\n}', 1)[0] + '\n}'
    test = '#include <ultra64.h>\n' + types + 'ResetRow D_800DCE50[2];\n' + body + """
static ResetNode nodes[8];
static int run(void) {
    int i, mask;
    if (sizeof(ResetRow) != 0x1A0) return 1;
    for (mask = 0; mask < 256; mask++) {
        D_800DCE50[0].head = D_800DCE50[1].head = 0;
        for (i = 7; i >= 0; --i) {
            nodes[i].value44 = 19;
            nodes[i].value48 = 37;
            nodes[i].next = D_800DCE50[i/4].head;
            if (mask & (1 << i)) D_800DCE50[i/4].head = &nodes[i];
        }
        func_1515C158();
        for (i = 0; i < 8; ++i) {
            int active = mask & (1 << i);
            if (nodes[i].value44 != (active ? 0 : 19)) return 2;
            if (nodes[i].value48 != (active ? -1 : 37)) return 3;
        }
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        path = Path(tmp) / 'reset.c'
        path.write_text(test)
        exe = Path(tmp) / 'reset'
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run([*native_command(opt), '-mstackrealign', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            subprocess.run([exe], check=True)
    print('Native cases per profile', 256)


if __name__ == '__main__':
    guest()
    native()
