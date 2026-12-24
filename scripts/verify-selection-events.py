"""Check the selection and release callbacks and their dispatchers against the US ROM."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.check_record_display_list_renderer_151582c8_pool import verify as verify_pool
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
SELECTION = 0x15158B3C
RELEASE = 0x151BD21C


def guest(cpu, handler, caller):
    data, end, stack = 0x300000, 0x301000, 0x301800
    cpu.mem_map(data, 0x2000)
    cpu.mem_map(0xDC000, 0x2000)
    calls = []

    def record_call(machine, address, size, context):
        calls.append(tuple(machine.reg_read(r) for r in (
            reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2)))

    cpu.hook_add(UC_HOOK_CODE, record_call, begin=handler, end=handler)
    selection = handler == SELECTION
    routes = [(55, 0), (55, 1), (85, 0), (85, 1)] if selection else [(12, 0)]
    regular = itertools.product(routes, range(256), range(4), (False, True), (False,))
    overlap = itertools.product(routes, (45,), range(4), (False,), (True,))
    count = 0
    for (kind, bank), command, match, tag_match, alias in itertools.chain(regular, overlap):
        buf = bytearray(range(256))*2
        if selection:
            cpu.mem_write(0xDCE50, bytes(0x340))
            cpu.mem_write(0xDCE50 + bank*0x1A0 + kind*4, struct.pack('>I', data))
            struct.pack_into('>I', buf, 8, 0)
            buf[12] = 0x55  # Generic 0x0F/0x10 release check misses.
            word = 0x40
        else:
            word = 0xC0
            struct.pack_into('>I', buf, 0x20, kind)
            struct.pack_into('>I', buf, 0x98, data+word)
            struct.pack_into('>H', buf, 0x1E, 0xA501)
        event = word-8 if alias else 256
        current = 0x80000001
        first = current if match & 1 else 0x12345678
        second = current if match & 2 else 0xFFFFFFFF
        struct.pack_into('>IIBB', buf, event, first, second, 0, 255)
        struct.pack_into('>IB', buf, word, current, second >> 24 if tag_match else 3)
        cpu.mem_write(data, bytes(buf))
        for register, value in [(reg.UC_MIPS_REG_A0, kind if selection else data),
                                (reg.UC_MIPS_REG_A1, data+event),
                                (reg.UC_MIPS_REG_A2, command | 0xAB000000),
                                (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, end)]:
            cpu.reg_write(register, value)
        if command == 0 and (match & 1 or tag_match):
            if selection:
                struct.pack_into('>IB', buf, word, 0, 0)
            else:
                buf[0x30] = 0
                buf[0x1F] |= 8
        elif command == 45 and match:
            struct.pack_into('>I', buf, word, second if match & 1 else first)
            buf[word+4] = buf[event+8+(match & 1)]
        calls.clear()
        cpu.emu_start(caller, end, count=288)
        assert calls == [(data, data+event, command)], (kind, bank, command, match, calls)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.mem_read(data, len(buf)) == buf, (kind, bank, command, match, tag_match, alias)
        assert cpu.mem_read(0xDD190, 1) == bytes(1)
        count += 1
    print(hex(handler), count, 'MIPS dispatcher cases passed')


def native(tmp, sources):
    unit, exe = tmp / 'events.c', tmp / 'events'
    source = sources[SELECTION]
    end = source.index('} Generated185560SelectionPair;')
    start = source.rindex('typedef struct', 0, source.index('} Generated185560Selection;'))
    code = 'typedef unsigned char u8; typedef int s32; typedef unsigned short u16;\n'
    code += source[start:end+len('} Generated185560SelectionPair;')] + '\n'
    for entry, source in sources.items():
        start = source.rindex(f'void func_{entry:X}(')
        code += source[start:source.index('\n}', start)+2] + '\n'
    code += """
static int run(void) {
    static Generated185560Selection selection;
    static union { u8 bytes[160]; void *align; } record;
    static s32 target[2];
    int cmd, match, tag;
    for (cmd = 0; cmd < 256; ++cmd)
    for (match = 0; match < 4; ++match)
    for (tag = 0; tag < 2; ++tag) {
        Generated185560SelectionPair pair = {match & 1 ? -2 : 1, match & 2 ? -2 : -1, 0, 255};
        u8 id = tag ? ((u8 *)&pair)[4] : 3;
        int release = cmd == 0 && ((match & 1) || tag);
        int next = -2;
        u8 nextId = id;
        if (cmd == 45 && match) {
            next = match & 1 ? pair.second : pair.first;
            nextId = match & 1 ? 255 : 0;
        }
        selection.current = target[0] = -2;
        selection.selector = ((u8 *)target)[4] = id;
        *(s32 **)(record.bytes+0x98) = target;
        *(u16 *)(record.bytes+0x1E) = 0xA501;
        record.bytes[0x30] = 42;
        func_15158B3C(&selection, &pair, cmd);
        func_151BD21C(record.bytes, (u8 *)&pair, cmd);
        if (selection.current != (release ? 0 : next)) return 1;
        if (selection.selector != (release ? 0 : nextId)) return 2;
        if (target[0] != next || ((u8 *)target)[4] != nextId) return 3;
        if (record.bytes[0x30] != (release ? 0 : 42)) return 4;
        if (*(u16 *)(record.bytes+0x1E) != (release ? 0xA509 : 0xA501)) return 5;
    }
    return 0;
}
"""
    unit.write_text(code + START.replace(
        'void _start', '__attribute__((force_align_arg_pointer)) void _start'))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), '-fno-strict-aliasing', unit, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, '2048 native cases per callback passed')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    sources = {}
    for handler, key, size in [(SELECTION, '185560', 148), (RELEASE, '1E73B0', 160)]:
        source = (GAME / f'src/game/generated_{key}.c').read_text()
        sources[handler] = source
        name = f'func_{handler:X}'
        assert name not in guards
        obj, _ = compile_owner(ROOT, tmp, source, name)
        if handler == SELECTION:
            assert verify_pool(obj)['verified']
            caller = 0x1516944C
            routines = [(caller, 0x1A4), (0x1516968C, 0x50)]
            entries = [(0x8008B4A8 + kind*0x34 + 0x1C, offset)
                       for kind, offset in [(55, 0x230AB0), (85, 0x2310C8)]]
        else:
            caller = 0x15147D1C
            routines = [(caller, 72)]
            entries = [(0x8008A390 + 12*4, 0x22EE80)]
        text, symbols, refs = parse_object(obj)
        i = symbols[name]['value']
        assert symbols[name]['size'] == size and not any(i <= k < i+size for k in refs)
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
        cpu.mem_map(0x15000000, 0x200000)
        cpu.mem_map(0x80000, 0x10000)
        for entry, length in routines + [(handler, size)]:
            at = elf_slot_offset(elf, entry, length)
            start = entry - 0x15000000 + 0x2D4B0
            code = rom[start:start+length]
            assert code == elf[at:at+length]
            if entry == handler:
                assert code == text[i:i+size]
            cpu.mem_write(entry, code)
        for addr, offset in entries:
            at = elf_slot_offset(elf, addr, 4)
            assert rom[offset:offset+4] == elf[at:at+4] == struct.pack('>I', handler)
            cpu.mem_write(addr & 0x7FFFFFFF, rom[offset:offset+4])
        assert rom.count(struct.pack('>I', handler)) == len(entries)
        for opcode in (0x08000000, 0x0C000000):
            assert struct.pack('>I', opcode | ((handler >> 2) & 0x3FFFFFF)) not in rom
        guest(cpu, handler, caller)
    native(tmp, sources)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
