"""Verify the actor water transition, its ordered MIPS stores and its dry callback."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_MEM_WRITE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = 'src/game/generated_10CCD0.c'
NAME = 'func_150DF820'
ENTRY = 0x150DF820
CALL = 0x15124B18


def compile_and_check(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    obj = f'build/{OWNER}.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    line, = [l for l in plan.splitlines() if f' -o {obj}.compact ' in l]
    raw = tmp / 'raw.o'
    subprocess.run([*shlex.split(line)[:-2], raw, source.relative_to(GAME)], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 152 and len(refs) == 5
    assert (code, refs) == payload(GAME / obj, NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    bound = struct.pack('>38I', *bound_blob(code, refs, symbols))
    rom = (GAME / 'conker.us.bin').read_bytes()
    offset = elf_slot_offset(elf, ENTRY, 160)
    retail = rom[0x10CCD0:0x10CD70]
    assert bound + bytes(8) == retail == elf[offset:offset+160]
    assert rom[0x22E154:0x22E158] == struct.pack('>I', ENTRY)
    assert symbols['func_15124B18'] == CALL
    for addr in (0x800A0F60, 0x800A0F64):
        pos = elf_slot_offset(elf, addr, 4)
        assert elf[pos:pos+4] == struct.pack('>f', 750)
    return bound


def guest(body):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, body)
    # The helper stub records a0 at 0x1000 then returns through ra.
    cpu.mem_write(CALL, bytes.fromhex('00000000 ac041000 03e00008 00000000'))
    cpu.mem_write(0xA0F60, struct.pack('>ff', 750, 750))
    base = 0x100000
    writes, calls = [], []

    def record(machine, access, addr, size, value, data):
        if base <= addr < base + 0x400:
            writes.append((addr-base, size, value & ((1 << (size*8))-1)))
        elif addr == 0x1000:
            calls.append((value & 0xFFFFFFFF, len(writes)))

    cpu.hook_add(UC_HOOK_MEM_WRITE, record)
    count = 0
    for wet in (0, 1, 128, 255):
        cpu.mem_write(0x1100AD, bytes([wet]))
        for level in (750., 749.99993896484375, 750.00006103515625, 0., float('inf'), float('nan')):
            for n in range(32):
                flags = ((0xA5A5A5A5 if n & 16 else 0) & ~0x5014) | sum(
                    bit for j, bit in enumerate((4, 16, 0x1000, 0x4000)) if n & (1 << j))
                data = bytearray([0xCC] * 0x400)
                struct.pack_into('>I', data, 0x84, flags)
                struct.pack_into('>f', data, 0x374, level)
                struct.pack_into('>I', data, 0x3D0, 0x80110000)
                cpu.mem_write(base, bytes(data))
                writes.clear()
                calls.clear()
                cpu.reg_write(reg.UC_MIPS_REG_A0, 0x80100000)
                cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
                cpu.reg_write(reg.UC_MIPS_REG_RA, ENTRY + 160)
                cpu.emu_start(ENTRY, ENTRY + 160, timeout=100000)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == ENTRY + 160
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80180000
                a = flags & ~0x4000
                b = a | 4
                c = b & ~0x1010
                expected = [(0x84, 4, v) for v in (a, b, c)]
                if wet:
                    expected += [(0x84, 4, b | 0x1010), (0x84, 4, (b | 0x1010) & ~4),
                                 (0x374, 4, 0x443B8000)]
                elif level == 750:
                    expected.append((0x1B4, 2, 3))
                assert writes == expected, (writes, expected)
                assert calls == ([(0x80100000, 4)] if not wet and level == 750 else [])
                for off, size, value in expected:
                    data[off:off+size] = value.to_bytes(size, 'big')
                assert cpu.mem_read(base, len(data)) == data
                count += 1
    print(count, 'guest cases with ordered stores and callback checks')


def native(tmp, source):
    harness = r"""
f32 D_800A0F60 = 750.0f, D_800A0F64 = 750.0f;
static struct108 actor;
static struct127 attached;
static int calls;
void func_15124B18(struct108 *p) {
    calls += p == &actor && p->unk1B4 == 3 ? 1 : 10;
}
static int run(void) {
    f32 levels[] = {750, 749, 751, __builtin_nanf("")};
    actor.unk3D0 = &attached;
    for (unsigned n = 0; n < 1024; ++n) {
        unsigned flags = n * 0x9E3779B9u;
        unsigned wet = (n >> 2) & 1;
        unsigned i = n & 3;
        unsigned expected = (flags & ~0x5014u) | (wet ? 0x1010u : 4u);
        calls = 0;
        actor.unk84 = flags;
        actor.unk374 = levels[i];
        actor.unk1B4 = -1;
        attached.in_water = wet ? 255 : 0;
        func_150DF820(&actor);
        if ((unsigned)actor.unk84 != expected || calls != (!wet && !i)) return 1;
        if (actor.unk1B4 != ((!wet && !i) ? 3 : -1)) return 1;
        if (wet || i != 3) {
            if (actor.unk374 != (wet ? 750 : levels[i])) return 1;
        } else if (!__builtin_isnan(actor.unk374)) return 1;
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = tmp / 'native.c', tmp / 'native'
    text = source.read_text()

    def run(body, opt):
        path.write_text(body + '\n' + harness)
        subprocess.run(native_command(opt) + [path, '-o', exe], cwd=GAME.parent, check=True)
        return subprocess.run([exe]).returncode

    for opt in ('-O0', '-O2', '-O3'):
        assert run(text, opt) == 0
    for old, new in [('~0x4000', '~0x2000'), ('!= 0', '== 0'), ('== D_800A0F64', '!= D_800A0F64'),
                     ('unk1B4 = 3', 'unk1B4 = 4')]:
        assert text.count(old) == 1 and run(text.replace(old, new), '-O2') == 1
    print('1024 native cases per profile, four negative controls')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        source = GAME / OWNER
        guest(compile_and_check(tmp, source, GAME / 'retail_word_patches.us.csv'))
        native(tmp, source)
