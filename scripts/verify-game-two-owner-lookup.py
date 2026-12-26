"""Check the two-owner lookup and all four retail direct call sites."""
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_PC, UC_MIPS_REG_S1, UC_MIPS_REG_SP, UC_MIPS_REG_V0

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = 'build/src/game/generated_182C30.c.o'
NAME = 'func_15155FD4'


def guest():
    check_compiler({OBJ: [(NAME, 84, 4)]})
    code, refs = payload(GAME / OBJ, NAME)
    assert list(refs) == [0, 12, 4, 8]
    linked = struct.pack('>21I', *bound_blob(code, refs, elf_order=True))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    calls = [0x1514D1B8, 0x15155810, 0x15155F48, 0x15155F9C]
    assert linked == rom[0x183484:0x1834D8]
    uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    uc.mem_map(0x15100000, 0x100000)
    uc.mem_map(0x80000, 0x80000)
    for addr in calls + [0x15155FD4]:
        size = 84 if addr == 0x15155FD4 else 8
        off = addr - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, addr, size)
        assert elf[pos:pos+size] == rom[off:off+size]
        uc.mem_write(addr, rom[off:off+size])
    count = 0
    for left, right in [((), ()), ((0, 7, 255), ()), ((), (7, 255)),
                        ((0, 7, 7), (7, 8)), ((5, 9), (6, 4, 255))]:
        first = {}
        for owner, keys in enumerate((left, right)):
            base = 0x80090000 + owner*0x100
            uc.mem_write(0xDCE50 + owner*0x1A0 + 0x140, struct.pack('>I', base if keys else 0))
            for i, key in enumerate(keys):
                node = base + i*32
                first.setdefault(key, node)
                nxt = node+32 if i+1 < len(keys) else 0
                uc.mem_write((node & 0x1FFFFFFF)+8, struct.pack('>I4xB', nxt, key))
        for call in calls:
            for key in [0, 4, 5, 6, 7, 8, 9, 255, 256, -1]:
                uc.reg_write(UC_MIPS_REG_SP, 0x800F0000)
                uc.reg_write(UC_MIPS_REG_S1, key & 0xFFFFFFFF)
                uc.mem_write(0xF0018, struct.pack('>i', key))
                uc.reg_write(UC_MIPS_REG_A0, 0x800C0000)
                uc.mem_write(0xC3E78, bytes([key & 255]))
                # Use the KSEG0 alias through the call and its delay slot.
                end = (call + 8) | 0x80000000
                uc.emu_start(call | 0x80000000, end, timeout=100000)
                assert uc.reg_read(UC_MIPS_REG_PC) == end
                actual_key = key & 255 if call in calls[2:] else key
                assert uc.reg_read(UC_MIPS_REG_V0) == first.get(actual_key, 0)
                count += 1
    print('Guest caller cases', count)


def native():
    src = (GAME / 'src/game/generated_182C30.c').read_text()
    types = src[src.index('typedef struct LookupNode15155FD4'):src.index('extern LookupOwner15155FD4')]
    body = src[src.index('s32 func_15155FD4(s32 key) {'):].split('\n}', 1)[0] + '\n}'
    test = '#include <ultra64.h>\n' + types + 'LookupOwner15155FD4 D_800DCE50[2];\n' + body + """
static LookupNode15155FD4 nodes[8];
static int run(void) {
    int i, mask, key;
    if (sizeof(LookupOwner15155FD4) != 0x1A0) return 1;
    for (mask = 0; mask < 256; mask++) {
        for (i = 7; i >= 0; --i) {
            nodes[i].key = (i % 4) * 85;
            nodes[i].next = D_800DCE50[i/4].head;
            if (mask & (1 << i)) D_800DCE50[i/4].head = &nodes[i];
        }
        for (key = -1; key <= 256; ++key) {
            s32 want = 0;
            for (i = 0; i < 8; i++)
                if ((mask & (1 << i)) && nodes[i].key == key) {
                    want = (s32)&nodes[i];
                    break;
                }
            if (func_15155FD4(key) != want) return 2;
        }
        D_800DCE50[0].head = D_800DCE50[1].head = 0;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        path = Path(tmp) / 'lookup.c'
        path.write_text(test)
        exe = Path(tmp) / 'lookup'
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run([*native_command(opt), '-mstackrealign', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            subprocess.run([exe], check=True)
    print('Native cases per profile', 256*258)


if __name__ == '__main__':
    guest()
    native()
