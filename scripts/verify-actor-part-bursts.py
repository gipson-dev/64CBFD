"""Verify actor-part literal pools, ordered references and the shared burst packet."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
                                UC_MIPS_REG_PC)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT/'conker'
UNITS = (
    ('actor_part_burst', 'func_15138E98', 0x800A48C4, 13, 440, 61),
    ('scaled_part_burst', 'func_15139768', 0x800A4900, 8, 387, 48),
    ('default_part_burst', 'func_15139D74', 0x800A4920, 6, 310, 35),
    ('four_part_burst', 'func_1513A6E0', 0x800A4970, 6, 310, 35),
    ('paired_part_burst', 'func_1513ABB8', 0x800A4988, 6, 320, 35),
    ('two_part_burst', 'func_1513B0F8', 0x800A49A0, 6, 311, 35),
    ('two_resource_burst', 'func_1513A5E0', 0x800A4960, 4, 64, 13),
)

# IDO assigns different saved registers for the owner, mask, slot and context.
# Only the prologue can reorder saves. The saved register/offset pairs stay fixed.
REGISTER_MAPS = {
    'func_15139D74': ({21: 30, 22: 21, 23: 22, 30: 23}, 28),
    'func_1513A6E0': ({21: 30, 22: 21, 23: 22, 30: 23}, 28),
    'func_1513ABB8': ({22: 30, 23: 22, 30: 23}, 22),
    'func_1513B0F8': ({21: 22, 22: 21}, 9),
}


def check_registers(name, body, padded, refs):
    if name not in REGISTER_MAPS:
        assert body == padded
        return
    registers, count = REGISTER_MAPS[name]
    saves, retail_saves = [], []
    changed = 0
    for i, ((raw,), (retail,)) in enumerate(zip(struct.iter_unpack('>I', body),
                                                struct.iter_unpack('>I', padded))):
        if raw == retail:
            continue
        changed += 1
        assert i * 4 not in refs
        op = raw >> 26
        if i < 12 and raw >> 21 == 0x57D:  # sw ..., offset(sp)
            saves.append(raw)
            retail_saves.append(retail)
            continue
        if op == 0:
            assert raw & 63 in (0x21, 0x25)  # addu or or
            fields = (21, 16, 11)
        elif op == 0x31:  # lwc1 uses a floating-point destination
            fields = (21,)
        else:
            assert op in (0x0C, 0x23, 0x24, 0x2B)  # andi, lw, lbu, sw
            fields = (21, 16)
        for shift in fields:
            reg = raw >> shift & 31
            raw ^= (reg ^ registers.get(reg, reg)) << shift
        assert raw == retail, (name, i)
    assert changed == count and sorted(saves) == sorted(retail_saves)


HARNESS = """
s32 D_800A4268[2];
f32 D_800A4270[2];
static int calls, failed;
void func_15152190(Configuration161520 *p, s32 *ids, f32 *scales, s32 count,
                   f32 bias, u8 mode, u8 slot, s32 context) {
    if (ids != D_800A4268 || scales != D_800A4270 || count != 2 || bias != 0 ||
        mode != 1 || slot != calls || context != -calls ||
        p->count != 7 || p->countRange != 7 || p->position.x != calls ||
        p->position.y != -2 || p->position.z != 3 || p->angle || p->angleRange != 255 ||
        p->pitch != -50 || p->pitchRange != 27 || p->speed != 4 || p->speedRange != 4 ||
        p->vertical != -0.43f || p->verticalRange != 0.272f || p->lifetime != 25 ||
        p->lifetimeRange != 40 || p->scale != 0.0201f || p->scaleRange != p->scale ||
        p->spread != 20.187f) failed = 1;
    calls++;
}

int run(void) {
    for (int i = 0; i < 256; i++) {
        Position161520 pos = {i, -2, 3};
        func_1513A5E0(&pos, i, -i);
    }
    return sizeof(Configuration161520) != 60 || failed || calls != 256;
}
"""


def check_burst(read):
    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x400000)
    vm.mem_map(0x15000000, 0x200000)
    entry, helper, stop = 0x1513A5E0, 0x15152190, 0x15000100
    vm.mem_write(entry, read(entry, 256))
    vm.mem_write(0xA4960, read(0x800A4960, 16))
    vm.mem_write(helper, struct.pack('>II', 0x03E00008, 0))
    calls = []

    def submit(cpu, pc, size, user):
        packet, ids, scales, count = [cpu.reg_read(UC_MIPS_REG_A0+i) for i in range(4)]
        assert (ids, scales, count) == (0x800A4268, 0x800A4270, 2)
        args = cpu.mem_read(cpu.reg_read(UC_MIPS_REG_SP)+16, 16)
        assert args == struct.pack('>3Ii', 0, 1, slot, -slot)
        assert cpu.mem_read(packet, 60) == struct.pack(
            '>ii3f4h4f2h3f', 7, 7, slot, -2, 3, 0, 255, -50, 27,
            4, 4, -0.43, 0.272, 25, 40, 0.0201, 0.0201, 20.187)
        calls.append(slot)

    vm.hook_add(UC_HOOK_CODE, submit, begin=helper, end=helper)
    for slot in range(256):
        vm.mem_write(0x30000, struct.pack('>3f', slot, -2, 3))
        for i, arg in enumerate((0x30000, slot, -slot)):
            vm.reg_write(UC_MIPS_REG_A0+i, arg)
        vm.reg_write(UC_MIPS_REG_SP, 0x70000)
        vm.reg_write(UC_MIPS_REG_RA, stop)
        vm.emu_start(entry, stop, count=100)
        assert vm.reg_read(UC_MIPS_REG_PC) == stop and vm.reg_read(UC_MIPS_REG_SP) == 0x70000
    assert calls == list(range(256))


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()

    def read(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        return elf[pos:pos+size]

    obj = private/'game_161520.o' if private else C/'build/src/game_161520.c.o'
    if not private:
        dry = subprocess.check_output(['make', '-nB', obj.relative_to(C)], cwd=C, text=True)
    with tempfile.TemporaryDirectory(dir=C/'build') as temp, (C/'conker.us.bin').open('rb') as rom:
        tmp = Path(temp)
        for unit, name, base, floats, words, count in UNITS:
            if private:
                raw = Path(str(obj)+'.'+unit+'.compact')
            else:
                cmd, = [shlex.split(part) for line in dry.splitlines() for part in line.split(' && ')
                        if part.startswith('../ido/') and '/'+unit+'.c' in part]
                raw = tmp/(unit+'.o')
                cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
                subprocess.run(cmd, cwd=C, check=True)
            body, refs = payload(raw, name)
            padded, bindings = payload(obj, name)
            assert len(body) == len(padded) == words*4 and len(refs) == count
            check_registers(name, body, padded, refs)
            translated = {i: [(k, f'D_{base:08X}' if s == '.rodata' else s) for k, s in rows]
                          for i, rows in refs.items()}
            assert list(translated.items()) == list(bindings.items())
            rom.seek(base-0x7FE5B540)
            size = floats*4
            assert sections(raw)['.rodata'][1][:size] == read(base, size) == rom.read(size)
            entry = int(name[5:], 16)
            rom.seek(entry-0x15000000+0x2D4B0)
            assert read(entry, len(body)) == rom.read(len(body))
        src = (private or C/'src/game/translation_units')/'two_resource_burst.c'
        test = tmp/'native.c'
        test.write_text(src.read_text()+HARNESS+START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-I', private or C/'include', '-mstackrealign',
                           test, '-o', tmp/'native'], cwd=ROOT, check=True)
            subprocess.run([tmp/'native'], check=True)
    check_burst(read)
    print('Verified 2,142 words, 262 ordered relocations, 49 floats and 256 burst channels')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
