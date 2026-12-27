"""Verify both particle flag schedules against IDO, the linked ELF and the US ROM."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import body
from tools.patch_generated_slice_ld import load_game_data_layout
from tools.tests import game_random_particle_150b5e34_guest as particle
from tools.tests import game_random_particle_150b5e34_callers as parents
from tools.tests import game_random_particle_150b5e34_native as native
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

RANDOM = 'src/game/generated_E2DA0.c'
SPRAY = 'src/game_2062D0.c'
ROM = (GAME / 'conker.us.bin').read_bytes()
ELF = (GAME / 'build/conker.us.elf').read_bytes()
SYMS = {n: r[1] for _, n, r, _ in symbol_rows(ELF) if n}


def linked(address, length):
    pos = elf_slot_offset(ELF, address, length)
    result = ELF[pos:pos+length]
    if address >= 0x80000000:
        start, base, _, _ = load_game_data_layout(GAME)
        offset = start + address - base
    else:
        offset = address - 0x15000000 + 0x2D4B0
    assert result == ROM[offset:offset+length]
    return result


def compile_and_check(tmp, source, entry, count, sites):
    name = 'func_%08X' % entry
    target = 'build/' + source + '.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + target + '.compact ' in line)
    raw = tmp / (name + '.o')
    subprocess.run(cmd[:-2] + [raw, source], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    assert len(refs) == sites and len(code) == count * 4 and SYMS[name] == entry
    assert (code, refs) == payload(GAME / target, name)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    words = bound_blob(code, refs, SYMS)
    assert struct.pack('>%dI' % count, *words) == linked(entry, count * 4)
    return words


def companion(tmp):
    words = compile_and_check(tmp, RANDOM, particle.ENTRY, 115, 5)
    cases = particle.cases()
    for c in cases:
        particle.check(words, c)
    with patch.object(parents, 'constants', return_value=linked(0x8009FCA0, 28)):
        for addr in parents.PARENTS:
            linked(addr, 508)
            for c in cases[:256]:
                parents.verify(parents.Connected(words, c, addr, ROM).run(), c)
    source = (GAME / RANDOM).read_text()
    with patch.object(native.p, 'OUT', tmp):
        result = native.main(source)
        assert result['source_installed']
        assert result['cases_per_profile'] == 1024 and result['negative_controls'] == 11
    print('Companion', len(cases), 'guest cases and 512 parent calls')


def spray_guest(words):
    point = struct.pack('>fff', -1.5, 3.25, 7.0)
    size = struct.pack('>f', 192.5)
    entry = 0x151DC034
    rng, submit = SYMS['func_150ADA20'], SYMS['func_15130280']
    style, flags = linked(0x800AB320, 13), linked(0x800AB330, 13)
    default = linked(0x800A5480, 12)
    assert linked(0x151C5868, 4) == struct.pack('>I', 0x0D47700D)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(entry, struct.pack('>139I', *words))
    for addr in (rng, submit):
        cpu.mem_write(addr, bytes.fromhex('03e0000800000000'))
    for addr, value in [(0xAB320, style), (0xAB330, flags), (0xA5480, default), (0x50000, point)]:
        cpu.mem_write(addr, value)
    sp, end = 0x80300000, 0x151FF000

    def hook(m, pc, length, user):
        if pc == rng:
            m.reg_write(reg.UC_MIPS_REG_V0, draws.pop(0))
        elif pc == submit:
            assert not draws and not packets
            args = [m.reg_read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                                             reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3)]
            assert args == [sp - 112, 1, 0, 0]
            assert m.mem_read(0x300000 - 160 + 16, 8) == struct.pack('>II', channel, 0x76543210)
            packets.append(bytes(m.mem_read(0x300000 - 112, 112)))

    cpu.hook_add(UC_HOOK_CODE, hook)
    for idx, flip, channel in itertools.product(range(13), range(4), (0, 255)):
        draws, packets = [flip >> 1, flip & 1], []
        cpu.mem_write(0x300000 - 160, b'\xA5' * 160)
        cpu.mem_write(0x300010, struct.pack('>III', idx, channel, 0x76543210))
        for r, value in [(reg.UC_MIPS_REG_SP, sp), (reg.UC_MIPS_REG_RA, end),
                         (reg.UC_MIPS_REG_A0, 0x80050000), (reg.UC_MIPS_REG_A1, int.from_bytes(size, 'big')),
                         (reg.UC_MIPS_REG_A2, 0x1234AB), (reg.UC_MIPS_REG_A3, 0xFFFB)]:
            cpu.reg_write(r, value)
        cpu.emu_start(entry, end, count=300)
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        mask = 0x1C201 | (flip << 6) | (0x800000 if flags[idx] else 0)
        expected = struct.pack('>IIHhII', 0x200005, 0x9F0600, 0x4403, -5, 0, 0)
        expected += bytes([255]*7 + [171, 255, style[idx]]) + struct.pack('>hhh', 4, 63, 1)
        expected += struct.pack('>f', 1.) + size*2 + point + default*2
        expected += struct.pack('>III', 0, mask, 0) + bytes([6, 8, 255, 255, 255, 0, 255, 165])
        expected += struct.pack('>h', 1000) + b'\xA5\xA5' + struct.pack('>f', 1000.)
        assert packets == [expected], (idx, flip, channel)
    print('Spray 104 guest cases')


def spray_native(tmp):
    source = (GAME / SPRAY).read_text()
    end = source.index('} SprayParticle;') + len('} SprayParticle;')
    packet = source[source.rindex('typedef struct {', 0, end):end]
    function = body(source, 'func_151DC034')
    driver = """
#include <ultra64.h>
typedef struct { f32 x, y, z; } TrailPosition151DA6F8;
""" + packet + """
_Static_assert(sizeof(SprayParticle) == 112, "spray packet");
static TrailPosition151DA6F8 D_800A5480 = {3, 4, 5};
static u8 D_800AB320[13], D_800AB330[13];
static int idx, flip, draws, submits, failed;
static s32 func_150ADA20(void) { return draws++ ? flip & 1 : flip >> 1; }
static void *func_15130280(void *ptr, u8 count, void *owner, s32 mode, u8 channel, s32 context) {
    SprayParticle *p = ptr;
    u32 flags = 0x1C201 | (flip << 6) | ((idx & 1) ? 0x800000 : 0);
    submits++;
    failed |= count != 1 || owner || mode || channel != 255 || context != 0x76543210 ||
        draws != 2 || p->flags != 0x200005 || p->field04 != 0x9F0600 ||
        p->style != idx + 7 || p->mode != 0x4403 || p->lifetime != -5 ||
        p->field0C || p->field10 || p->field54 || p->field5C ||
        p->field1E != 4 || p->field20 != 63 || p->field22 != 1 ||
        p->position.x != -1.5f || p->position.y != 3.25f || p->position.z != 7 ||
        p->velocity.x != 3 || p->velocity.y != 4 || p->velocity.z != 5 ||
        p->acceleration.x != 3 || p->acceleration.y != 4 || p->acceleration.z != 5 ||
        p->width != 192.5f || p->height != 192.5f || p->scale != 1 ||
        p->renderFlags != flags || p->opacity != 255 || p->limit != 1000 || p->range != 1000;
    for (int i = 0; i < 9; ++i) failed |= p->color[i] != (i == 7 ? 171 : 255);
    for (int i = 0; i < 6; ++i) failed |= p->callbacks[i] != ((s8[]){6,8,-1,-1,-1,0})[i];
    return NULL;
}
@body
static int run(void) {
    TrailPosition151DA6F8 point = {-1.5f, 3.25f, 7};
    for (idx = 0; idx < 13; ++idx) {
        D_800AB320[idx] = idx + 7;
        D_800AB330[idx] = idx & 1;
        for (flip = 0; flip < 4; ++flip) {
            draws = 0;
            func_151DC034(&point, 192.5f, 171, -5, idx, 255, 0x76543210);
        }
    }
    return failed || submits != 52;
}
"""
    path, exe = tmp / 'spray.c', tmp / 'spray'
    variants = (function, function.replace('0x4000 | ', ''), function.replace('0x800000 :', '0 :'),
                function.replace('callbacks[1] = 8', 'callbacks[1] = 7'))
    assert len(set(variants)) == 4
    for variant in variants:
        path.write_text(driver.replace('@body', variant) + START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt) + ['-mstackrealign', path, '-o', exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != function)
    print('Spray 52 native cases and three controls per profile')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        tmp = Path(directory)
        spray_native(tmp)
        spray_guest(compile_and_check(tmp, SPRAY, 0x151DC034, 139, 9))
        companion(tmp)
