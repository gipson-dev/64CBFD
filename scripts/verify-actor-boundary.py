"""Compare the direct actor boundary routine with retail and SDK32."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_random_curve_record import START

ENTRY = 0x15055E50
NAME = 'func_15055E50'
UNIT = 'src/game/actor_boundary.c'
OWNER = 'build/src/game_83300.c.o'
CYLINDERS = [(0, 0, -10, 20, 20), (50, -4, -5, 10, 12),
             (2, 3, -10, 20, 0x8007), (-2, 1, 0, 4, 0x8005)]


def check_slot(tmp, elf, rom):
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    args, = [shlex.split(cmd) for line in plan.splitlines() for cmd in line.split(' && ')
             if ' -o ' + OWNER + '.actor_boundary.compact ' in cmd]
    assert args[-1] == UNIT
    obj = tmp / 'boundary.o'
    subprocess.run([*args[:-2], obj, UNIT], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert code == fitted and len(code) == 768
    assert refs[288] == [('R_MIPS_HI16', '.rodata')]
    assert refs[292] == [('R_MIPS_LO16', '.rodata')]
    translated = {pos: [(kind, 'D_8009943C' if sym == '.rodata' else sym)
                        for kind, sym in values] for pos, values in refs.items()}
    assert translated == bindings
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY and symbols['D_8009943C'] == 0x8009943C
    offset = elf_slot_offset(elf, ENTRY, 768)
    raw = struct.pack('>192I', *bound_blob(code, translated, symbols))
    at = ENTRY - 0x15000000 + 0x2D4B0
    assert raw == elf[offset:offset + 768] == rom[at:at + 768]
    return raw


def cases(code, constants):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x100000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(0x99438, constants)
    actor, groups, entries = 0x30000, 0x40000, 0x50000
    cpu.mem_write(entries, b''.join(struct.pack('>hhhhH', *c) for c in CYLINDERS))
    for ident, gate, kind, count, y, (x, z) in itertools.product(
            (1, 58), (99, 100), (0, 1, 2, 3, 4), (0, 1, 2, 3, 4), (-11, -10, 0, 10, 11),
            ((0, 0), (2, 3), (20, 0), (29, -3), (50, 4), (1300, -1301))):
        data = bytearray(812)
        data[4], data[0x13D] = ident, gate
        struct.pack_into('>fff', data, 20, x, y, z)
        struct.pack_into('>I', data, 0xF4, 0x410)
        cpu.mem_write(actor, bytes(data))
        cpu.mem_write(0xD18B0, struct.pack('>I', 0 if kind == 1 else groups))
        cpu.mem_write(groups, struct.pack('>IHHIHH', entries, count, 3, entries, count, 2) + bytes(8))
        for r, value in ((reg.UC_MIPS_REG_A0, actor), (reg.UC_MIPS_REG_A1, kind),
                         (reg.UC_MIPS_REG_SP, 0x180000), (reg.UC_MIPS_REG_RA, 0x15000000)):
            cpu.reg_write(r, value)
        cpu.emu_start(ENTRY, 0x15000000, count=3000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x15000000
        result = cpu.mem_read(actor, 812)
        for off in (20, 28, 0xF4):
            data[off:off+4] = result[off:off+4]
        assert data == result
        a, b = struct.unpack_from('>f4xf', data, 20)
        yield ident, gate, kind, count, x, y, z, a.hex()+'f', b.hex()+'f', struct.unpack_from('>I', data, 0xF4)[0]


def native(tmp, rows, sentinel):
    text = '#include "cbfd_function_names.h"\n' + (GAME / UNIT).read_text()
    text += '\nf32 D_80099438 = ' + sentinel.hex() + 'f;\n'
    text += 'static ActorBoundary entries[] = {' + ','.join(
        '{' + ','.join(map(str, c)) + '}' for c in CYLINDERS) + '};\n'
    text += 'static const struct {int id, gate, kind, count; f32 x,y,z,a,b; int flags;} rows[] = {\n'
    text += ',\n'.join('{' + ','.join(map(str, row)) + '}' for row in rows)
    text += """
};
ActorBoundaryGroup *D_800D18B0;
f32 sqrtf(f32 x) { return __builtin_sqrtf(x); }
static int run(void) {
    static struct127 actor;
    static ActorBoundaryGroup groups[] = {{entries,0,3},{entries,0,2},{0,0,0}};
    for (unsigned i = 0; i < sizeof(rows)/sizeof(*rows); ++i) {
        actor.id = rows[i].id;
        actor.unk13D = rows[i].gate;
        actor.x_position = rows[i].x;
        actor.y_position = rows[i].y;
        actor.z_position = rows[i].z;
        actor.unkF4 = 0x410;
        groups[0].count = groups[1].count = rows[i].count;
        D_800D18B0 = rows[i].kind == 1 ? 0 : groups;
        func_15055E50(&actor, rows[i].kind);
        if (actor.x_position != rows[i].a || actor.z_position != rows[i].b ||
            actor.unkF4 != rows[i].flags || actor.y_position != rows[i].y) return 1;
    }
    return 0;
}
""" + START
    src, exe = tmp / 'native.c', tmp / 'native'
    for opt, bias, expected in [('-O0', '0.1f', 0), ('-O2', '0.1f', 0), ('-O2', '0.2f', 1)]:
        src.write_text(text.replace('+ 0.1f;', '+ ' + bias + ';'))
        subprocess.run([*native_command(opt), '-mstackrealign', '-fno-math-errno', src, '-o', exe],
                       cwd=GAME.parent, check=True)
        assert subprocess.run([exe], timeout=10).returncode == expected


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    pos = elf_slot_offset(elf, 0x80099438, 8)
    constants = elf[pos:pos+8]
    assert constants == rom[0x2275E0+0x99438-0x82B20:][:8]
    assert constants[4:] == struct.pack('>f', 0.1)
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        rows = list(cases(check_slot(tmp, elf, rom), constants))
        native(tmp, rows, struct.unpack_from('>f', constants)[0])
        print('192 direct words, guest cases and cases per native profile:', len(rows))
