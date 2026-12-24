"""Check the slot 8 marker fade against the linked MIPS callback and native C."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP,
                                UC_MIPS_REG_PC, UC_MIPS_REG_V0)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT/'conker'
HARNESS = """
f32 D_800BE9A4;
f32 func_151CC1D4(u8 *resource) { return *(f32 *)resource; }

int run(void) {
    f32 buffer[54] = {0};
    u8 *resource = (u8 *)buffer;
    MarkerTint151CBC60 *state = (MarkerTint151CBC60 *)(resource + 0x70);
    for (int mask = 0; mask < 32; mask++) {
        buffer[0] = mask & 1 ? 2 : 0;
        buffer[7] = -1;
        state->previous = 0;
        state->scale = 0.25f;
        state->height = 16;
        state->flags = 0x80 | (mask & 2);
        D_800BE9A4 = mask & 4 ? 0.5f : 1;
        state->remaining = (mask >> 3) == 1 ? 1 : (mask >> 3) * 10;
        for (int i = 0; i < 4; i++) {
            state->target[i] = 100 + i;
            state->start[i] = 170 + i;
            resource[43+i] = 0;
        }
        if (func_151CBC60(resource) != 1 || state->previous != buffer[0] ||
            buffer[7] != (mask & 1 ? 9 : -1)) return 1;
        f32 left = ((mask >> 3) == 1 ? 1 : (mask >> 3) * 10) - (mask & 2 ? D_800BE9A4 : 0);
        if (state->remaining != left || state->flags != (0x80 | (left > 0 ? mask & 2 : 0))) return 2;
        for (int i = 0; i < 4; i++)
            if (resource[43+i] != (mask & 2 ? 100+i+(left > 0 ? (int)(2*left) : 0) : 0)) return 3;
    }
    return 0;
}
"""


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()

    def read(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        return elf[pos:pos+size]

    entry = 0x151CBC60
    assert read(0x8008ACE8, 4) == struct.pack('>I', entry)
    obj = private/'generated_1F4650.o' if private else C/'build/src/game/generated_1F4650.c.o'
    with tempfile.TemporaryDirectory(dir=C/'build') as temp:
        tmp = Path(temp)
        if private:
            raw = Path(str(obj)+'.marker_tint.compact')
        else:
            dry = subprocess.check_output(['make', '-nB', obj.relative_to(C)], cwd=C, text=True)
            line, = [x for x in dry.splitlines() if x.startswith('../ido/') and 'marker_tint.c' in x]
            cmd = shlex.split(line.split(' && ')[0])
            raw = tmp/'marker.o'
            cmd[cmd.index('-o')+1] = raw.relative_to(C).as_posix()
            subprocess.run(cmd, cwd=C, check=True)
        body, refs = payload(raw, 'func_151CBC60')
        final, bindings = payload(obj, 'func_151CBC60')
        assert len(body) == 1396 and body == final and len(refs) == 5
        translated = {i: [(k, 'D_800AAEBC' if s == '.rodata' else s) for k, s in rows]
                      for i, rows in refs.items()}
        assert list(translated.items()) == list(bindings.items())
        off = 0x800AAEBC - 0x7FE5B540
        with (C/'conker.us.bin').open('rb') as rom:
            rom.seek(off)
            assert sections(raw)['.rodata'][1][:4] == read(0x800AAEBC, 4) == rom.read(4) == struct.pack('>f', 1/35)
        src = private/'marker_tint.c' if private else C/'src/game/marker_tint.c'
        test = tmp/'native.c'
        test.write_text(src.read_text()+HARNESS+START)
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', test, '-o', tmp/'native'], cwd=ROOT, check=True)
            subprocess.run([tmp/'native'], check=True)

    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x400000)
    vm.mem_map(0x15000000, 0x200000)
    vm.mem_write(entry, read(entry, 1396))
    vm.mem_write(0xAAEBC, read(0x800AAEBC, 4))
    # Return the controlled sample from resource[0] in f0.
    vm.mem_write(0x151CC1D4, struct.pack('>II', 0x03E00008, 0xC4800000))
    for mask in range(32):
        sample = 2 if mask & 1 else 0
        delta = 0.5 if mask & 4 else 1
        ticks = (0, 1, 20, 30)[mask >> 3]
        data = bytearray(216)
        struct.pack_into('>f', data, 0, sample)
        struct.pack_into('>f', data, 28, -1)
        data[124] = 128 | (mask & 2)
        struct.pack_into('>f', data, 144, 0.25)
        struct.pack_into('>10f', data, 156, 170, 171, 172, 173, 100, 101, 102, 103, 16, ticks)
        vm.mem_write(0x30000, bytes(data))
        vm.mem_write(0xBE9A4, struct.pack('>f', delta))
        vm.reg_write(UC_MIPS_REG_A0, 0x30000)
        vm.reg_write(UC_MIPS_REG_SP, 0x70000)
        vm.reg_write(UC_MIPS_REG_RA, 0x15000100)
        vm.emu_start(entry, 0x15000100, count=400)
        assert vm.reg_read(UC_MIPS_REG_PC) == 0x15000100
        assert vm.reg_read(UC_MIPS_REG_SP) == 0x70000 and vm.reg_read(UC_MIPS_REG_V0) == 1
        if sample:
            struct.pack_into('>f', data, 28, 9)
            struct.pack_into('>f', data, 152, sample)
        if mask & 2:
            left = ticks - delta
            struct.pack_into('>f', data, 192, left)
            if left <= 0:
                data[124] = 128
            data[43:47] = bytes(100+i+int(max(0, left)*2) for i in range(4))
        assert vm.mem_read(0x30000, 216) == data, mask
    print('Marker tint verified in MIPS and three SDK32 profiles, 32 cases each')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
