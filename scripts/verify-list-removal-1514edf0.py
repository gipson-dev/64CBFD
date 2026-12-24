"""Verify list removal at all 18 direct callers directly from unpatched IDO output."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_PC,
                                UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_S1, UC_MIPS_REG_S4)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
ENTRY = 0x1514EDF0
FIND = 0x1514ED3C
FREE = 0x1516972C


def guest(rom, code):
    m = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    calls = [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal]
    assert len(calls) == 18
    sites = [0x15000000 + i - 0x2D4B0 for i in calls]
    for page in {x & ~4095 for x in [ENTRY, FREE, 0x200000, *sites]}:
        m.mem_map(page, 4096)
    m.mem_write(FIND, rom[0x17C1EC:0x17C1EC+ENTRY-FIND])
    m.mem_write(ENTRY, code)
    owner, key = 0x200000, 0x200400
    nodes = [0x200600 + i*32 for i in range(5)]
    def put(addr, value):
        m.mem_write(addr, struct.pack('>I', value))

    def get(addr):
        return int.from_bytes(m.mem_read(addr, 4), 'big')

    for offset, pc in zip(calls, sites):
        m.mem_write(pc, rom[offset:offset+8])
        for size in range(6):
            for mask in range(1 << size):
                top = 0x200E00 + 8*(mask & 1)
                put(owner+0x2F4, nodes[0] if size else 0)
                for i, node in enumerate(nodes[:size]):
                    put(node+16, key if mask >> i & 1 else key+4)
                    put(node+20, nodes[i+1] if i+1 < size else 0)
                    put(node+24, nodes[i-1] if i else 0)
                for off in (0, 16, 24, 44):
                    put(key+off, owner)
                for reg in (UC_MIPS_REG_A0, UC_MIPS_REG_S1, UC_MIPS_REG_S4):
                    m.reg_write(reg, key)
                m.reg_write(UC_MIPS_REG_A1, owner)
                m.reg_write(UC_MIPS_REG_SP, top)
                start = pc
                kept = []
                for i, node in enumerate(nodes[:size]):
                    if not (mask >> i & 1):
                        kept.append(node)
                        continue
                    m.emu_start(start, FREE, count=256)
                    assert m.reg_read(UC_MIPS_REG_PC) == FREE
                    assert m.reg_read(UC_MIPS_REG_A0) == node
                    m.mem_write(node, b'\xA5'*32)
                    start = m.reg_read(UC_MIPS_REG_RA)
                m.emu_start(start, pc+8, count=256)
                assert m.reg_read(UC_MIPS_REG_PC) == pc+8
                assert m.reg_read(UC_MIPS_REG_SP) == top
                assert get(owner+0x2F4) == (kept[0] if kept else 0)
                for i, node in enumerate(kept):
                    assert get(node+20) == (kept+[0])[i+1]
                    assert get(node+24) == (kept[i-1] if i else 0)


def native(tmp, source):
    src = tmp / 'test.c'
    first = source.index('typedef struct GameListNode')
    typedef = source[first:source.index('} GameListNode;', first)+15]
    functions = '\n'.join(body(source, 'func_'+name) for name in ('1514ED3C','1514ED8C','1514EDF0'))
    src.write_text('#include <ultra64.h>\n' + typedef + r"""
static GameListNode nodes[5];
static unsigned freed;
static void func_1516972C(GameListNode *node) {
    freed |= 1U << (node-nodes);
    node->next = node->prev = NULL;
}
""" + functions + r"""
static int run(void) {
    struct {u8 pad[0x2F4]; GameListNode *head;} owner;
    for(unsigned n=0;n<=5;n++) for(unsigned mask=0;mask<(1U<<n);mask++) {
        freed=0;
        owner.head=n ? nodes : NULL;
        for(unsigned i=0;i<n;i++) {
            nodes[i].unk10=(mask>>i & 1) ? -7 : 3;
            nodes[i].next=i+1<n ? nodes+i+1 : NULL;
            nodes[i].prev=i ? nodes+i-1 : NULL;
        }
        func_1514EDF0(-7,(u8 *)&owner);
        if(freed!=mask) return 1;
        GameListNode *p=owner.head, *prev=NULL;
        for(unsigned i=0;i<n;i++) if(!(mask>>i & 1)) {
            if(p!=nodes+i || p->prev!=prev) return 2;
            prev=p;
            p=p->next;
        }
        if(p) return 3;
    }
    return 0;
}
""" + START)
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'test'
        subprocess.run(native_command(opt) + [src, '-o', exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)


def verify(tmp):
    source = (GAME / 'src/game/generated_179F30.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'effect')
    text, symbols, refs = parse_object(obj)
    name = 'func_1514EDF0'
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert all(r['function'] != name for r in csv.DictReader(stream))
    i = symbols[name]['value']
    assert symbols[name]['size'] == 128
    reloc = {k-i: v for k, v in refs.items() if i <= k < i+128}
    assert reloc == {56: [('R_MIPS_26', 'func_1514ED3C')], 80: [('R_MIPS_26', 'func_1514ED8C')]}
    code = struct.pack('>32I', *bound_blob(text[i:i+128], reloc))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert code == rom[0x17C2A0:0x17C2A0+128]
    guest(rom, code)
    native(tmp, source)
    print('32 exact words, 1134 guest cases and three native profiles passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
