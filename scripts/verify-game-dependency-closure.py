"""Exercise rescan order and the scene-start call into dependency activation."""
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_PC

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob

OBJ = 'build/src/game/generated_C9EC0.c.o'
NAME = 'func_1509CDDC'
CALL = 0x151E3130


def cases():
    for root in range(204):
        yield root, {}, {}
        yield root, {root: [(root+1) % 204], (root+1) % 204: [root]}, {}
    yield 203, {203: [11, 11], 11: [3], 3: [0]}, {11: 1}
    yield 0, {0: [203], 203: [17], 17: [0]}, {203: 3}
    yield 45, {203: [199, 0], 199: [2]}, {203: 3, 45: 2}


def guest():
    check_compiler({OBJ: [(NAME, 136, 4)]})
    code, refs = payload(GAME / OBJ, NAME)
    linked = struct.pack('>34I', *bound_blob(code, refs, elf_order=True))
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert linked == rom[0xCA28C:0xCA314]
    uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    uc.mem_map(0x15000000, 0x200000)
    uc.mem_map(0x80000, 0x80000)
    for addr, off, size in [(CALL, 0x2105E0, 8), (0x1509CCB4, 0xCA164, 0x274)]:
        pos = elf_slot_offset(elf, addr, size)
        assert elf[pos:pos+size] == rom[off:off+size]
        uc.mem_write(addr, rom[off:off+size])
    uc.mem_write(0xD2E4C, struct.pack('>I', 0x800A0000))
    # Use empty secondary callback lists. Primary lists run through the real activator.
    uc.mem_write(0xA0100, b'\xff\xff')
    for i in range(204):
        uc.mem_write(0x8743C + 20*i, struct.pack('>II', 0x800A0100, 0x800B0000 + 16*i))
    for n, (root, edges, initial) in enumerate(cases(), 1):
        state = bytearray(204)
        for i, value in initial.items():
            state[i] = value
        lists = bytearray(b'\xff' * (16*204))
        for i, targets in edges.items():
            for j, target in enumerate(targets):
                struct.pack_into('>H', lists, 16*i + 2*j, target)
        uc.mem_write(0xB0000, bytes(lists))
        uc.mem_write(0xD2E70, bytes(state))
        uc.mem_write(0xA0000, bytes(26))
        uc.mem_write(0xF0028, struct.pack('>I', root))
        uc.reg_write(UC_MIPS_REG_SP, 0x800F0000)
        uc.emu_start(CALL | 0x80000000, (CALL+8) | 0x80000000, timeout=500000)
        assert uc.reg_read(UC_MIPS_REG_PC) == ((CALL+8) | 0x80000000)
        assert uc.reg_read(UC_MIPS_REG_SP) == 0x800F0000
        bits = bytearray(26)
        pending = [root] + [i for i in initial if initial[i] == 3]
        while pending:
            for child in edges.get(pending.pop(), []):
                bits[child >> 3] |= 1 << (child & 7)
                if state[child] != 3:
                    state[child] = 3
                    pending.append(child)
        assert uc.mem_read(0xD2E70, 204) == state
        assert uc.mem_read(0xA0000, 26) == bits
    print('Guest scene call cases', n)


def native():
    src = (GAME / 'src/game/generated_C9EC0.c').read_text()
    body = src[src.index('void func_1509CDDC(s32 resource) {'):].split('\n}', 1)[0] + '\n}'
    test = """typedef int s32;
unsigned char D_800D2E70[204];
int order[50000], calls;
s32 func_1509CCF4(s32 i) {
    order[calls++] = i;
    if (i > 0 && D_800D2E70[i-1] != 3) {
        D_800D2E70[i-1] = 3;
        return 1;
    }
    return 0;
}
""" + body + """
int main(void) {
    for (int root = 0; root < 204; ++root) {
        calls = 0;
        for (int i = 0; i < 204; ++i) D_800D2E70[i] = 2;
        func_1509CDDC(root);
        int pos = 0;
        if (order[pos++] != root) return 1;
        for (int first = root-1; first >= 0; --first)
            for (int i = first; i < root; ++i)
                if (order[pos++] != i) return 2;
        if (calls != pos) return 3;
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
    print('Native 204 descending chains per profile')


if __name__ == '__main__':
    guest()
    native()
