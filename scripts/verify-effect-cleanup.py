"""Exercise the six effect cleanup callbacks through the US dispatch tables."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_PC

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_remaining_donor_candidates import body
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT / 'conker'
# Selector, paired callbacks, local cleanup, paired common handlers.
PAIRS = [
    (33, (0x1518E4CC, 0x1518E4F8), 0x1518E4A0, (0x15169804, 0x15169824)),
    (37, (0x15190464, 0x15190490), 0x15190454, (0x151617C4, 0x151617E4)),
    (32, (0x15190840, 0x1519086C), 0x15191400, (0x15169804, 0x15169824)),
]


def native(source):
    code = ['#include <ultra64.h>', '#include "structs.h"',
            'typedef struct { u8 unused; } ActiveResetOwner15191400;',
            'static void *expected; static int count, fail; static u32 seen[2];']
    types = {0x1518E4A0: 'u8', 0x15190454: 'u8', 0x15191400: 'ActiveResetOwner15191400',
             0x15169804: 'struct102', 0x15169824: 'struct102',
             0x151617C4: 'struct225', 0x151617E4: 'struct225'}
    for address, typ in types.items():
        code.append(f'void func_{address:X}({typ} *p) {{ if (p != expected || count >= 2) fail = 1; '
                    f'else seen[count++] = 0x{address:X}; }}')
    calls = ['static int run(void) {']
    for kind, callbacks, cleanup, handlers in PAIRS:
        typ = 'struct225' if kind == 37 else 'struct102'
        for entry, handler in zip(callbacks, handlers):
            code.append(body(source, f'func_{entry:X}'))
            calls.append(f'{{ static {typ} record; void (*callback)({typ} *) = func_{entry:X}; '
                         'expected = &record; count = 0; callback(&record); '
                         f'if (fail || count != 2 || seen[0] != 0x{cleanup:X} || seen[1] != 0x{handler:X}) return 1; }}')
    with tempfile.TemporaryDirectory(dir=C/'build') as tmp:
        path = Path(tmp)/'callbacks.c'
        path.write_text('\n'.join(code + calls + ['return 0;}', START]))
        for opt in ('-O0', '-O2', '-O3'):
            subprocess.run(native_command(opt)+['-mstackrealign', path, '-o', path.with_suffix('')], cwd=ROOT, check=True)
            subprocess.run([path.with_suffix('')], check=True)


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    native((private/'1BA1D0.c' if private else C/'src/game/generated_1BA1D0.c').read_text())
    rom = (C/'conker.us.bin').read_bytes()
    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    vm.mem_map(0, 0x400000)
    vm.mem_map(0x15000000, 0x200000)
    record, link, stack, stop = 0x30000, 0x40000, 0x70000, 0x15000100

    def install(addr, size):
        start = elf_slot_offset(elf, addr, size)
        data = elf[start:start+size]
        off = addr - (0x7FE5B540 if addr >= 0x80000000 else 0x15000000-0x2D4B0)
        assert data == rom[off:off+size]
        vm.mem_write(addr & 0x1FFFFFFF, data)
        return data

    def trace(cpu, pc, size, user):
        visited.add(pc)
        if pc in stubs or pc == 0x15190454:
            events.append((pc, cpu.reg_read(UC_MIPS_REG_A0)))
        if pc in stubs:
            cpu.reg_write(UC_MIPS_REG_A0, 0xDEAD)

    vm.hook_add(UC_HOOK_CODE, trace)
    stubs = {0x151696DC, 0x1515F10C, 0x1518E4A0, 0x15191400}
    for _, _, _, handlers in PAIRS:
        stubs.update(handlers)
    for pc in stubs:
        vm.mem_write(pc, struct.pack('>II', 0x03E00008, 0))
    install(0x15190454, 16)
    runs = 0
    for kind, callbacks, cleanup, handlers in PAIRS:
        for index, entry in enumerate(callbacks):
            if kind == 37:
                caller, length = (0x15161804, 0x15161860)[index], 92
                slot = (0x8008B208, 0x8008B2B0)[index] + kind*4
            else:
                caller, length = ((0x1516972C, 112), (0x1516979C, 104))[index]
                slot = (0x8008B4D0, 0x8008B4D4)[index] + kind*52
            install(caller, length)
            install(entry, 44)
            assert install(slot, 4) == struct.pack('>I', entry)
            for flag in ((0, 2) if kind == 37 else (0,)):
                for phase in (0, 8):
                    visited = set()
                    events = []
                    vm.mem_write(record + (18 if kind == 37 else 0), bytes([kind]))
                    vm.mem_write(record+14, bytes([flag]))
                    vm.mem_write(record+20, struct.pack('>I', link))
                    vm.mem_write(record+64, struct.pack('>I', link))
                    vm.mem_write(link+132, b'ABCD')
                    vm.reg_write(UC_MIPS_REG_A0, record)
                    vm.reg_write(UC_MIPS_REG_SP, stack+phase)
                    vm.reg_write(UC_MIPS_REG_RA, stop)
                    vm.emu_start(caller, stop, count=120)
                    assert vm.reg_read(UC_MIPS_REG_PC) == stop
                    assert set(range(entry, entry+44, 4)) <= visited
                    prefix = [(0x151696DC, record)]
                    if kind == 37:
                        prefix = [(0x1515F10C, link)] if flag else []
                    assert events == prefix+[(cleanup, record), (handlers[index], record)], events
                    assert vm.reg_read(UC_MIPS_REG_SP) == stack+phase and vm.reg_read(UC_MIPS_REG_RA) == stop
                    assert vm.mem_read(link+132, 4) == (bytes(4) if kind == 37 else b'ABCD')
                    runs += 1
    print(runs, 'connected guest paths and six typed callbacks at three native profiles passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
