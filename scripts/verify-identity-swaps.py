"""Check the twenty owner identity handlers against their US slots and record layouts."""
import csv
import itertools
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_owner_radial_height_match import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.check_actor_ring_proximity_151987cc_pool import verify as verify_pool
from tools.check_framebuffer_bounds_150ce200_pool import verify as verify_bounds
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / 'conker'
# Unit, entry, table slot, raw words, slot bytes, release commands
HANDLERS = [
    ('1CA420', 0x1519E818, 4, 45, 180, (0,)),
    ('1028F0', 0x150D596C, 40, 48, 192, (0, 3, 0x2F)),
    ('F2820', 0x150C5D0C, 1, 43, 180, (0,)),
    ('1028F0', 0x150D7068, 9, 43, 184, (0,)),
    ('11C2B0', 0x150F1020, 10, 45, 180, (0, 0x43)),
    ('1DD500', 0x151B19A4, 15, 45, 180, (0, 0x13)),
    ('1DD500', 0x151B1FAC, 17, 43, 180, (0,)),
    ('FB600', 0x150CE694, 2, 43, 172, (0,)),
    ('1028F0', 0x150D6E60, 8, 43, 172, (0,)),
    ('11C2B0', 0x150F088C, 10, 43, 172, (0,)),
    ('1BFDD0', 0x15193234, 16, 43, 172, (0,)),
    ('1BFDD0', 0x151932E0, 22, 43, 176, (0,)),
    ('1CA420', 0x1519E570, 2, 43, 172, (0,)),
    ('1D0840', 0x151A4D88, 1, 43, 172, (0,)),
    ('1D6E80', 0x151ABD54, 9, 43, 172, (0,)),
    ('FC5F0', 0x150CF484, 43, 43, 172, (0,)),
    ('E2880', 0x150B5840, 35, 43, 176, (0,)),
    ('1FA770', 0x151D08F0, 49, 46, 184, (0, 24)),
    ('1C2C60', 0x15198054, 3, 47, 188, (0, 2, 8)),
    ('1C2C60', 0x1519986C, 14, 47, 188, (0, 2, 38)),
]


# Dispatcher, extent, registry VA and ROM offsets, length, selector and link offsets
ACTOR_DISPATCH = (0x15131C2C, 88, 0x80089878, 0x22E338, 14, 0x75, 0xA8)
EMBEDDED = {
    0x150C5D0C: (0x150C5CC4, 72, 0x800887C8, 0x22D288, 2, 0x38, 0xC8),
    0x150D7068: ACTOR_DISPATCH,
    0x150F1020: ACTOR_DISPATCH,
    0x150CE694: (0x15160090, 72, 0x8008B0E4, 0x22FBA4, 3, 0x14, 0x18),
    0x150D6E60: ACTOR_DISPATCH,
    0x150F088C: (0x151416E8, 220, 0x8008A02C, 0x22EAEC, 18, 0x168, 0x170),
}


def guest(rom, elf, entry, code, slot, releases):
    bound = entry in (0x15198054, 0x1519986C)
    parent, length, table, start, count = (
        (0x15147D1C, 72, 0x8008A390, 0x22EE50, 20) if bound else
        (0x15149434, 92, 0x8008A8D8, 0x22F398, 74))
    selector, word = 0x13, 0x100 if bound else 0x28
    if entry in EMBEDDED:
        parent, length, table, start, count, selector, word = EMBEDDED[entry]
    helper = 0x151993B4 if entry == 0x15198054 else 0x1516972C
    data, packet, stack, end = 0x300000, 0x300200, 0x301800, 0x301000
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    clears_global = entry == 0x1519E818
    global_addr = 0xE0920
    if clears_global:
        cpu.mem_map(0xE0000, 0x1000)
    cpu.mem_map(data, 0x2000)
    cpu.mem_map(0x80000, 0x10000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(entry, code)
    for addr, offset, size in [(parent, parent-0x15000000+0x2D4B0, length), (table, start, count*4)]:
        at = elf_slot_offset(elf, addr, size)
        assert elf[at:at+size] == rom[offset:offset+size]
        cpu.mem_write(addr & 0x7FFFFFFF, rom[offset:offset+size])
    assert struct.unpack_from('>I', rom, start+slot*4)[0] == entry
    assert rom.count(struct.pack('>I', entry)) == 1
    assert struct.pack('>I', 0x0C000000 | ((entry >> 2) & 0x3FFFFFF)) not in rom
    cases = itertools.product(range(256), range(4), (False,))
    overlaps = itertools.product((45,), range(4), (True,))
    for cmd, match, overlap in itertools.chain(cases, overlaps):
        buf = bytearray(range(256))*3
        if bound:
            struct.pack_into('>I', buf, 0x20, slot)
            struct.pack_into('>I', buf, 0x98, data+word)
        else:
            buf[selector] = slot
        if parent == 0x15131C2C:
            struct.pack_into('>I', buf, 0x68, 0x4000)
        first = 0x80000000 if match & 1 else 1
        second = 0x80000000 if match & 2 else 2
        struct.pack_into('>IB', buf, word, 0x80000000, 0x80)
        struct.pack_into('>IIBB', buf, 512, first, second, 0, 255)
        post = entry == 0x150F088C and cmd in (0x22, 0x24, 0x25) and match == 0
        if post:
            buf[512] = slot
        # Overlap the two companion bytes with the destination word. A swap
        # must read its companion after the word has been overwritten.
        if overlap:
            # Two layouts place the selector inside the overlapping event.
            # Keep that high byte intact for both matching and distinct keys.
            if word-8 <= selector < word:
                assert selector in (word-8, word-4)
                first = (slot << 24) | (0 if match & 1 else 1)
                second = (slot << 24) | (0 if match & 2 else 2)
                struct.pack_into('>I', buf, word, slot << 24)
            struct.pack_into('>II', buf, word-8, first, second)
        if clears_global:
            initial = struct.pack('>I', packet)
            cpu.mem_write(global_addr, initial)
        cpu.mem_write(data, bytes(buf))
        for register, value in [(reg.UC_MIPS_REG_A0, data), (reg.UC_MIPS_REG_A1, data+word-8 if overlap else packet),
                                (reg.UC_MIPS_REG_A2, cmd | 0xAB000000),
                                (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, end)]:
            cpu.reg_write(register, value)
        if cmd == 45 and match:
            struct.pack_into('>I', buf, word, second if match & 1 else first)
            buf[word+4] = buf[(word if overlap else 520) + (match & 1)]
        # The release layout uses byte 4 of the packet as the identity.
        if post and cmd != 0x22:
            buf[0x169] = 255 if cmd == 0x24 else 2
        stop = helper if (cmd in releases and match) or (post and cmd == 0x22) else end
        cpu.emu_start(parent, stop, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop, (entry, cmd, match)
        if stop == helper:
            assert cpu.reg_read(reg.UC_MIPS_REG_A0) == data
            if clears_global:
                assert cpu.mem_read(global_addr, 4) == initial
                cpu.mem_write(global_addr, struct.pack('>I', data))
            cpu.emu_start(cpu.reg_read(reg.UC_MIPS_REG_RA), end, count=40)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        if clears_global:
            assert cpu.mem_read(global_addr, 4) == (bytes(4) if stop == helper else initial)
        assert cpu.mem_read(data, len(buf)) == buf, (entry, cmd, match)


HARNESS = r"""
static int run(void) {
    static union { s32 align; u8 bytes[512]; } record, expected;
    static s32 packet[3];
    int command, match, i;
    for (command = 0; command < 256; ++command) {
        for (match = 0; match < 4; ++match) {
            s32 current = 0x12345678;
            packet[0] = match & 1 ? current : 1;
            packet[1] = match & 2 ? current : 2;
            ((u8 *)packet)[8] = 0;
            ((u8 *)packet)[9] = 255;
            for (i = 0; i < 512; ++i) record.bytes[i] = i;
            if (WORD == 256) {
                u8 *state = record.bytes + WORD;
                __builtin_memcpy(record.bytes + 0x98, &state, 4);
            }
            __builtin_memcpy(record.bytes + WORD, &current, 4);
            record.bytes[WORD+4] = 0x78;
            expected = record;
            if (command == 45 && match) {
                s32 next = match & 1 ? packet[1] : packet[0];
                __builtin_memcpy(expected.bytes + WORD, &next, 4);
                expected.bytes[WORD+4] = match & 1 ? 255 : 0;
            }
            D_800E0920 = (u8 *)packet;
            calls = 0;
            FUNCTION(record.bytes, PACKET, command);
            if (CHECK_GLOBAL && D_800E0920 != (calls ? NULL : (u8 *)packet)) return 3;
            if (calls != ((RELEASES) && match)) return 2;
            for (i = 0; i < 512; ++i)
                if (record.bytes[i] != expected.bytes[i]) return 1;
        }
    }
    return 0;
}
"""


def native(tmp, source, name, key, releases):
    start = source.index('void ' + name + '(')
    body = source[start:source.index('\n}', start)+2]
    definitions = """typedef unsigned char u8;
typedef int s32;
typedef void struct260;
typedef void struct102;
#define NULL ((void *)0)
static u8 *D_800E0920;
static int calls;
void func_1516972C(void *p) { ++calls; D_800E0920 = p; }
void func_151993B4(void *p) { ++calls; }
"""
    payload = ('PayloadOwnerLink', 'PayloadOwnerLinkEvent')
    embedded = ('EmbeddedOwnerLink', 'OwnerLinkEvent')
    types = {'FB600': embedded, '1028F0': embedded, '11C2B0': embedded, '1BFDD0': embedded,
             '1CA420': payload, '1D0840': payload, '1D6E80': payload, '1FA770': (),
             'FC5F0': ('LinkStateFC5F0', 'LinkSwap'), 'E2880': ('OwnerReference', 'LinkSwap'),
             '1C2C60': ('BoundObjectReference', 'ReferenceSwap')}
    special = {
        'func_150C5D0C': ('AttachmentIdentityF2820', 'IdentitySwap'),
        'func_150F1020': ('IdentityEvent11C2B0', 'IdentitySwap'),
        'func_151B19A4': ('OwnerIdentity1DD500', 'OwnerIdentityEvent1DD500'),
        'func_151B1FAC': ('RecordIdentity1DD500', 'IdentitySwap'),
    }
    for typ in (special[name] if name in special else types[key]):
        end = source.index('} ' + typ + ';')
        definitions += source[source.rindex('typedef struct', 0, end):end+len(typ)+3] + '\n'
    unit, exe = tmp / 'native.c', tmp / 'native'
    word = EMBEDDED[int(name[5:], 16)][-1] if int(name[5:], 16) in EMBEDDED else (256 if key == '1C2C60' else 40)
    harness = HARNESS.replace('FUNCTION', name).replace('WORD', str(word))
    harness = harness.replace('PACKET', '(u8 *)packet' if name in ('func_150CF484', 'func_150F088C') else '(s32)packet')
    harness = harness.replace('RELEASES', ' || '.join(f'command == {c}' for c in releases))
    harness = harness.replace('CHECK_GLOBAL', str(int(name == 'func_1519E818')))
    unit.write_text(definitions + body + harness + START.replace(
        'void _start', '__attribute__((force_align_arg_pointer)) void _start'))
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*native_command(opt), '-fno-strict-aliasing', unit, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    objects = {}
    for key, entry, slot, count, size, releases in HANDLERS:
        source = (GAME / f'src/game/generated_{key}.c').read_text()
        name = f'func_{entry:X}'
        assert name not in guards
        if key not in objects:
            objects[key], _ = compile_owner(ROOT, tmp, source, name)
        obj = objects[key]
        if key == 'FB600':
            assert verify_bounds(obj)['verified']
        if key == '1C2C60':
            assert verify_pool(obj, GAME / 'game_flamethrower_15198570_owner.json')['verified']
        text, symbols, refs = parse_object(obj)
        i = symbols[name]['value']
        assert symbols[name]['size'] == count*4
        relocs = {k-i: v for k, v in refs.items() if i <= k < i+count*4}
        if entry == 0x1519E818:
            assert relocs == {0x44: [('R_MIPS_26', 'func_1516972C')],
                              0x4C: [('R_MIPS_HI16', 'D_800E0920')],
                              0x50: [('R_MIPS_LO16', 'D_800E0920')]}, relocs
        else:
            assert len(relocs) == 1
        code = struct.pack(f'>{count}I', *bound_blob(text[i:i+count*4], relocs))
        at = elf_slot_offset(elf, entry, size)
        start = entry - 0x15000000 + 0x2D4B0
        assert code.ljust(size, b'\0') == elf[at:at+size] == rom[start:start+size]
        guest(rom, elf, entry, code, slot, releases)
        native(tmp, source, name, key, releases)
        print(name, '1028 dispatcher cases and 3 x 1024 native cases passed', flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
