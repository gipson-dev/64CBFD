"""Check signed 16.16 menu interpolation, dispatch slot 7 and division traps."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests.test_game_projected_packet_draw import native_command

UNIT = 'src/game/generated_E4070.c'
NAME = 'func_150B73F0'
ENTRY = 0x150B73F0
PARENT = 0x15168BAC
TABLE = 0x8008CA20


def images(tmp):
    target = 'build/'+UNIT+'.o'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if '/cc -c ' in line and ' -o '+target+'.compact ' in line]
    obj = tmp/'interpolate.o'
    subprocess.run(cmd[:-2]+[obj, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    assert len(code) == 148 and not refs and (code, refs) == payload(GAME/target, NAME)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    elf = (GAME/'build/conker.us.elf').read_bytes()
    rom = (GAME/'conker.us.bin').read_bytes()
    syms = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert syms[NAME] == ENTRY and syms['D_8008CA20'] == TABLE

    def checked(address, size):
        pos = elf_slot_offset(elf, address, size)
        offset = address-0x14FD2B50 if address < 0x80000000 else 0x2314E0
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return elf[pos:pos+size]

    assert code == checked(ENTRY, 148)
    registry = checked(TABLE, 44)
    assert struct.unpack_from('>I', registry, 28)[0] == ENTRY
    return code, registry, checked(PARENT, 56)


def cases():
    endpoints = [(-32768, 32767, 32767, -32768), (0, 0, 0, 0),
                 (300, -130, -700, 37), (-31, -32, -32, -31), (1, 2, 17, 13)]
    for (x, y, ex, ey), elapsed, duration in itertools.product(
            endpoints, (-32768, -16385, -127, -1, 0, 1, 7, 1024, 32767),
            (-2147483648, -32768, -7, -1, 0, 1, 2, 3, 32767, 2147483647)):
        if duration == 0 or (elapsed == -32768 and duration == -1):
            yield (x, y, duration, ex, ey, elapsed), None
            continue
        magnitude = abs(elapsed) * 65536 // abs(duration)
        scale = -magnitude if (elapsed < 0) != (duration < 0) else magnitude

        def coordinate(start, end):
            product = ((end-start)*scale + 2**31) % 2**32 - 2**31
            return start + product // 65536

        yield (x, y, duration, ex, ey, elapsed), (coordinate(x, ex), coordinate(y, ey))


def guest(code, registry, caller):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    record, stack, stop = 0x11000, 0x1F000, 0x12000
    cpu.mem_map(0x10000, 0x10000)
    cpu.mem_map(0x8C000, 0x1000)
    cpu.mem_write(TABLE & 0x1FFFFFFF, registry)
    for addr, body in ((ENTRY, code), (PARENT, caller)):
        cpu.mem_map(addr & ~4095, 4096)
        cpu.mem_write(addr, body)
    seen = set()
    traps = []

    def observe(machine, pc, size, user):
        seen.add(pc)
        if pc in (ENTRY+13*4, ENTRY+19*4):
            traps.append(pc)
            machine.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, observe, begin=ENTRY, end=ENTRY+147)
    for start, index in ((ENTRY, 7), (PARENT, 7), (PARENT, 0)):
        for args, result in cases():
            bank = bytearray([0xA5]*288)
            bank[16+0xE4] = index
            struct.pack_into('>hhihhh', bank, 16+0x18, *args)
            cpu.mem_write(record-16, bytes(bank))
            cpu.reg_write(reg.UC_MIPS_REG_A0, record)
            cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            traps.clear()
            cpu.emu_start(start, stop, count=80)
            if index and result is None:
                assert traps == [ENTRY+4*(13 if args[2] == 0 else 19)]
            else:
                assert not traps and cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
                if index:
                    struct.pack_into('>ff', bank, 16+0x2C, *result)
            assert cpu.mem_read(record-16, len(bank)) == bank, (start, args)
    assert seen == set(range(ENTRY, ENTRY+148, 4))
    print('37 words, direct, registry and skipped paths with both break sites passed')


def native(tmp):
    source = (GAME/UNIT).read_text()
    pos = source.index('void '+NAME+'(')
    body = source[source.rindex('typedef struct {', 0, pos):source.index('\n}', pos)+2]
    rows = [','.join(map(str, args+result)) for args, result in cases() if result is not None]
    harness = r'''
#include <ultra64.h>
#include <stddef.h>
BODY
_Static_assert(offsetof(MenuInterpolationRecord, elapsed)==0x24, "elapsed");
_Static_assert(offsetof(MenuInterpolationRecord, x)==0x2C, "output");
static const s32 vectors[][8] = {ROWS};
static void (*volatile callback)(void *) = func_150B73F0;
void _start(void) {
    int exitCode = 0;
    for (unsigned i=0; i<sizeof(vectors)/sizeof(vectors[0]); i++) {
        const s32 *v = vectors[i];
        MenuInterpolationRecord r = {0};
        r.startX=v[0]; r.startY=v[1]; r.duration=v[2];
        r.endX=v[3]; r.endY=v[4]; r.elapsed=v[5];
        callback(&r);
        if (r.x!=v[6] || r.y!=v[7]) exitCode=1;
    }
    __asm__ volatile("int $0x80" : : "a"(1), "b"(exitCode) : "memory");
    __builtin_unreachable();
}
'''.replace('ROWS', ',\n'.join('{'+row+'}' for row in rows))
    for opt in ('-O0', '-O2', '-O3'):
        for expected, variant in enumerate((body, body.replace('elapsed * 65536', 'elapsed * 32768'))):
            (tmp/'test.c').write_text(harness.replace('BODY', variant))
            subprocess.run(native_command(opt)+['-o', tmp/'test', tmp/'test.c'], cwd=GAME.parent, check=True)
            assert subprocess.run([tmp/'test'], timeout=10).returncode == expected
        print(opt, len(rows), 'defined cases and scale mutation passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        guest(*images(tmp))
        native(tmp)
