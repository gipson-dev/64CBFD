"""Check script command 28 and the packed object group dispatcher."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_A0

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, body
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.experiments.game_owner_radial_height_match import elf_slot_offset

GAME = ROOT / 'conker'
STATE, LOOKUP, GROUP = 0x15155F3C, 0x15155FD4, 0x15113E54
NODES, RECORDS, KEYS = 0x300000, 0x310000, 0x3C0000
CALLBACK, END, STACK = 0x3D0000, 0x3E0000, 0x3FF000


def word(v):
    return struct.pack('>I', v)


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x80000, 0x70000)
    cpu.mem_map(0x300000, 0x100000)
    cpu.mem_map(0x15110000, 0x50000)
    for entry, data in code.items():
        cpu.mem_write(entry, data)

    def run(entry):
        cpu.reg_write(UC_MIPS_REG_A0, 1)
        cpu.reg_write(UC_MIPS_REG_RA, END)
        cpu.reg_write(UC_MIPS_REG_SP, STACK)
        cpu.emu_start(entry, END, count=500)
        assert cpu.reg_read(UC_MIPS_REG_SP) == STACK

    cpu.mem_write(0xDCE50+0x140, word(NODES))
    cpu.mem_write(0xDCE50+0x1A0+0x140, word(NODES+64))
    for key in (0, 1, 2, 255):
        cpu.mem_write(0xC3E78, bytes([key]))
        for state in range(256):
            nodes = bytearray(128)
            for i, k in enumerate((0, 1, 2, 0)):
                if i % 2 == 0:
                    nodes[i*32+8:i*32+12] = word(NODES+32*(i+1))
                nodes[i*32+16:i*32+18] = bytes([k, state])
            cpu.mem_write(NODES, bytes(nodes))
            run(STATE)
            if key < 3:
                nodes[32*key+17] = {2: 0, 3: 2}.get(state, state)
            assert cpu.mem_read(NODES, 128) == nodes

    calls = []
    cpu.mem_write(CALLBACK, word(0x03E00008)+word(0))

    def visit(machine, pc, size, data):
        p = machine.reg_read(UC_MIPS_REG_A0)
        calls.append((p, bytes(machine.mem_read(p+90, 6)), bytes(machine.mem_read(p+128, 4))))
        machine.mem_write(p+90, b'abcdef')
        machine.mem_write(p+128, word(0xABCDEF01))

    cpu.hook_add(UC_HOOK_CODE, visit, begin=CALLBACK, end=CALLBACK)
    cpu.mem_write(0xDBEF4, word(RECORDS))
    cpu.mem_write(0xD23C0, word(KEYS))
    cpu.mem_write(0x87380, word(1))
    cpu.mem_write(0xDBF98, word(0))
    for tag in range(16):
        for mask in range(8):
            for index in (1, 4095):
                calls.clear()
                cpu.mem_write(0xDBEF0, word(mask & 1))
                cpu.mem_write(KEYS, struct.pack('>HHIHH', 0, 2, 0, 0x2000, (tag << 12) | index))
                for n, disabled in ((0, mask & 2), (index, mask & 4)):
                    rec = bytearray(160)
                    rec[56:60] = word(CALLBACK)
                    rec[110:112] = bytes([disabled, 64])
                    cpu.mem_write(RECORDS+n*160, bytes(rec))
                run(GROUP)
                expected = [RECORDS] * (0 if mask & 2 else 1+(mask & 1))
                if tag == 2 and not mask & 4:
                    expected.append(RECORDS+index*160)
                    assert calls[-1][1:] == ((bytes(6), bytes(4)) if mask & 2 else
                                              (b'abcdef', word(0xABCDEF01)))
                assert [x[0] for x in calls] == expected
    print('1024 state and 256 group guest cases passed', flush=True)


def native(tmp, functions):
    record = (GAME / 'src/game/generated_182C30.c').read_text()
    group = (GAME / 'src/game/generated_13D350.c').read_text()
    end = group.index('} ObjectCallbackGroup13D350;')
    declarations = (record[record.index('typedef struct LookupNode15155FD4'):record.index('} LookupNode15155FD4;')]
                    + '} LookupNode15155FD4;\n' + group[group.rindex('typedef struct {', 0, end):end]
                    + '} ObjectCallbackGroup13D350;\n')
    src = r'''
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#define NULL ((void *)0)
''' + declarations + r'''
static LookupNode15155FD4 node;
static u8 D_800C3E78;
static s32 func_15155FD4(s32 key) { return key==node.key ? (s32)&node : 0; }
static s32 D_800DBEF0;
static u32 D_800DBF98, D_80087380;
static ObjectCallbackGroup13D350 group;
static u8 *D_800D23C0 = (u8 *)&group;
static u8 objects[4096][160] __attribute__((aligned(4)));
static u8 *D_800DBEF4 = objects[0];
static int calls, error, index;
static void callback(u8 *p) {
    if (p != objects[calls ? index : 0]) error=1;
    if (calls && (*(s16 *)(p+90)!=-123 || *(s16 *)(p+92)!=456 ||
                  *(s16 *)(p+94)!=-789 || *(s32 *)(p+128)!=1234567)) error=2;
    *(s16 *)(p+90)=-123;
    *(s16 *)(p+92)=456;
    *(s16 *)(p+94)=-789;
    *(s32 *)(p+128)=1234567;
    calls++;
}
''' + functions + r'''
static int run(void) {
    if (__builtin_offsetof(LookupNode15155FD4,state)!=17 || sizeof(ObjectCallbackGroup13D350)!=24) return 1;
    for (int key=0; key<2; key++) {
        D_800C3E78=key;
        for (int state=0; state<256; state++) {
            node.state=state;
            func_15155F3C();
            int want=key ? state : state==2 ? 0 : state==3 ? 2 : state;
            if (node.state!=want) return 2;
        }
    }
    D_80087380=1;
    group.count=2;
    group.keys[0]=0x2000;
    for (int i=0; i<4096; i++) {
        *(void (**)(u8 *))(objects[i]+56)=callback;
        objects[i][111]=64;
    }
    for (int k=0; k<65536; k++) {
        calls=0;
        index=k&4095;
        group.keys[1]=k;
        func_15113E54(1);
        if (error || calls!=1+((k>>12)==2)) return 3;
    }
    return 0;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'groups.c', tmp / 'groups'
    for opt, revision, result in [('-O0', src, 0), ('-O2', src, 0), ('-O3', src, 0),
                                  ('-O2', src.replace('state == 3', 'state == 4'), 2),
                                  ('-O2', src.replace('packed & 0xFFF', 'packed & 0x7FF'), 3)]:
        path.write_text(revision)
        subprocess.run(native_command(opt)+['-fno-strict-aliasing', path, '-o', exe], check=True, cwd=ROOT)
        actual = subprocess.run([exe]).returncode
        assert actual == result, (opt, actual, result)
    print('Three native profiles passed and two negative controls fired')


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {r['function'] for r in csv.DictReader(stream)}
    code, functions = {}, []
    for unit, entry, count in [('182C30', STATE, 21), ('13D350', GROUP, 127)]:
        source = (GAME / ('src/game/generated_'+unit+'.c')).read_text()
        obj, _ = compile_owner(ROOT, tmp, source, 'raw'+unit)
        text, symbols, refs = parse_object(obj)
        name = f'func_{entry:08X}'
        assert name not in guards
        functions.append(body(source, name))
        i, size = symbols[name]['value'], symbols[name]['size']
        assert size == count*4
        reloc = {k-i: v for k, v in refs.items() if i <= k < i+size}
        data = b''.join(map(word, bound_blob(text[i:i+size], reloc)))
        at = entry - 0x15000000 + 0x2D4B0
        offset = elf_slot_offset(elf, entry, size)
        assert data == rom[at:at+size] == elf[offset:offset+size], name
        code[entry] = data
    assert rom[0x22AF2C:0x22AF30] == word(STATE)
    assert rom[0x46648:0x4664C] == word(0x0C000000 | ((GROUP >> 2) & 0x3FFFFFF))
    offset = elf_slot_offset(elf, LOOKUP, 84)
    code[LOOKUP] = elf[offset:offset+84]
    assert code[LOOKUP] == rom[0x183484:0x1834D8]
    guest(code)
    native(tmp, '\n'.join(functions))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
