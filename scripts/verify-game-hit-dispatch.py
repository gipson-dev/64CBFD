"""Verify actor hit dispatch from all retail call windows and compare native C."""
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_PC

NAME = 'func_1505D024'
ENTRY = 0x1505D024
OBJ = 'build/src/game_83300.c.o'
BASE, SOURCE = 0x800CC2D0, 0x800D121C
LOOKUP, RULES, APPLY = 0x1505C1A4, 0x1505C1E4, 0x1505B9C4


def guest(rom, elf):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, rom[0x2D4B0:0x2275E0])
    stack = 0x180000
    calls = []

    def reg(i):
        return cpu.reg_read(UC_MIPS_REG_0+i)

    def helper(uc, pc, size, data):
        if pc == LOOKUP:
            calls.append((pc, reg(4)))
            uc.reg_write(UC_MIPS_REG_0+2, 0x80120000)
        else:
            args = struct.unpack('>III', uc.mem_read(reg(29)+16, 12))
            calls.append((pc, reg(4), reg(5), reg(6), reg(7), *args))
            uc.reg_write(UC_MIPS_REG_0+2, 0x3456)

    for pc in (LOOKUP, RULES, APPLY):
        cpu.mem_write(pc, bytes.fromhex('03e0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    jal = struct.pack('>I', 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    sites = [i for i in range(0x2D4B0, 0x2275E0, 4) if rom[i:i+4] == jal]
    assert len(sites) == 29
    rows = []
    for number, start in enumerate(sites):
        pc = start - 0x2D4B0 + 0x15000000
        pos = elf_slot_offset(elf, pc, 8)
        assert elf[pos:pos+8] == rom[start:start+8]
        delay, = struct.unpack_from('>I', rom, start+4)
        for case in range(256):
            slot = (case + number) % 26
            target = BASE + 812*slot
            index = (case*37 + number) & 255
            command = ((case & 31) << 16) | index
            immune, stunned, health = case >> 5 & 1, case >> 6 & 1, case >> 7
            disabled = int((number+case) % 19 == 0)
            heading = 0 if delay == 0x3025 else 0x8000 + case
            # Slot 25 aliases the hit source. Its +0x7A heading is D_800D1296,
            # which the fixture initializes to 0xAAAA before the delay-slot load.
            if slot == 25 and delay == 0x9486007A:
                heading = 0xAAAA
            source = -1 if delay == 0x2407FFFF or case % 3 == 0 else case % 25
            actor = bytearray(812)
            actor[0x104], actor[0x125], actor[0x1CA] = stunned, immune, health
            struct.pack_into('>H', actor, 0x7A, heading)
            cpu.mem_write(target & 0x1FFFFFFF, bytes(actor))
            cpu.mem_write(0xC35EA, bytes([disabled]))
            cpu.mem_write(0xD154C, struct.pack('>I', BASE))
            cpu.mem_write(0xD1340, b'\xEE')
            cpu.mem_write(0xD1292, b'\xAA'*6)
            cpu.mem_write(0x110010, struct.pack('>i', source))
            cpu.mem_write(0x11AC30, struct.pack('>I', command))
            # Prepare the registers consumed by the original JAL delay slots.
            for r, value in [(4, target), (5, 0x120000 if delay == 0x8CA5AC30 else command),
                             (6, heading), (7, source), (10, heading), (14, heading),
                             (16, 0x110000), (24, heading), (29, stack)]:
                cpu.reg_write(UC_MIPS_REG_0+r, value & 0xFFFFFFFF)
            calls.clear()
            cpu.emu_start(pc, pc+8, count=180)
            assert cpu.reg_read(UC_MIPS_REG_PC) == pc+8 and reg(29) == stack and reg(16) == 0x110000
            rejected = (disabled or (case & 2 and immune) or (case & 4 and stunned)
                        or (not case & 16 and not health))
            expected = []
            result = 0
            if not rejected:
                table = 0x8009A9F8
                if case & 1:
                    expected.append((LOOKUP, BASE))
                    table = 0x80120000
                if case & 8:
                    expected.append((RULES, SOURCE, target, table, index, slot+1, 0, 7))
                    result = 0x3456
                else:
                    expected.append((APPLY, SOURCE, target, table, table, index, slot+1, 7))
                    result = 1 << slot
            assert calls == expected and reg(2) == result, (hex(pc), case, calls)
            owner = cpu.mem_read(0xD1340, 1)[0]
            left, gap, right = struct.unpack('>HHH', cpu.mem_read(0xD1292, 6))
            assert owner == (0xEE if rejected else source+1)
            assert gap == 0xAAAA and left == right == (0xAAAA if rejected else heading)
            rows.append((slot, command, heading, source, immune, stunned, health, disabled,
                         result, owner, left, len(calls)))
    return rows


HARNESS = """
#include <ultra64.h>
#include "structs.h"
typedef struct { u8 data[24]; } HitResponse;
struct127 D_800CC2D0[26], *D_800D154C = D_800CC2D0;
struct252 D_8009A9F8, alternate;
s32 D_800D121C;
s16 D_800D1292, D_800D1296;
u8 D_800C35EA, D_800D1340;
static const s32 rows[][12] = {
#include "rows.inc"
};
static const s32 *r;
static int calls, error;
struct252 *func_1505C1A4(struct127 *actor) {
    if (actor != D_800CC2D0 || calls++) error=1;
    return &alternate;
}
static void check(struct127 *src, struct127 *target, HitResponse *table, s32 index,
                  s32 slot, s32 damage, int rules) {
    int lookup = !!(r[1]&0x10000);
    if (src != (struct127 *)&D_800D121C || target != D_800CC2D0+r[0] ||
        table != (HitResponse *)(lookup ? &alternate : &D_8009A9F8) ||
        index != (r[1]&255) || slot != r[0]+1 || damage != 7 ||
        rules != !!(r[1]&0x80000) || calls != lookup) error=1;
    calls++;
}
s32 func_1505C1E4(struct127 *src, struct127 *target, HitResponse *table, s32 index,
                  s32 slot, s32 mask, s32 damage) {
    check(src,target,table,index,slot,damage,1);
    if (mask) error=1;
    return 0x3456;
}
void func_1505B9C4(struct127 *src, struct127 *target, HitResponse *table, HitResponse *overrides,
                   u8 index, s32 slot, u8 damage) {
    check(src,target,table,index,slot,damage,0);
    if (overrides != table) error=1;
}
BODY
__attribute__((force_align_arg_pointer)) void _start(void) {
    for (u32 i=0;i<sizeof(rows)/sizeof(rows[0]);i++) {
        r=rows[i]; calls=0;
        struct127 *actor=D_800CC2D0+r[0];
        actor->immune=r[4]; actor->stunned=r[5]; actor->health=r[6];
        D_800C35EA=r[7]; D_800D1340=0xEE; D_800D1292=D_800D1296=0xAAAA;
        if (func_1505D024(actor,r[1],r[2],r[3])!=r[8] || D_800D1340!=r[9] ||
            (u16)D_800D1292!=r[10] || D_800D1292!=D_800D1296 || calls!=r[11]) error=1;
    }
    __asm__ volatile("int $0x80"::"a"(1),"b"(error):"memory");
    __builtin_unreachable();
}
"""


def verify():
    check_compiler({OBJ: [(NAME, 416, 23)]})
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 416)
    assert elf[pos:pos+416] == rom[0x8A4D4:0x8A674]
    rows = guest(rom, elf)
    src = (GAME / 'src/game_83300.c').read_text()
    body = src[src.index('s32 func_1505D024(struct127 *target'):].split('\n}', 1)[0] + '\n}'
    with tempfile.TemporaryDirectory(dir='/tmp') as td:
        d = Path(td)
        (d/'rows.inc').write_text(''.join('{' + ','.join(map(str, row)) + '},\n' for row in rows))
        for opt in ('-O0', '-O2', '-O3'):
            variants = [body]
            if opt == '-O2':
                variants.extend([body.replace('0x100000', '0x200000'), body.replace('0xFF', '0x7F'),
                                 body.replace('sourceSlot + 1', 'sourceSlot + 2')])
            for i, variant in enumerate(variants):
                (d/'test.c').write_text(HARNESS.replace('BODY', variant))
                subprocess.run(native_command(opt)+[d/'test.c', '-o', d/'native'], cwd=GAME.parent, check=True)
                assert subprocess.run([d/'native']).returncode == int(i != 0), (opt, i)
    print(len(rows), 'cases per profile, 29 call sites, three negative controls, zero guards')


if __name__ == '__main__':
    verify()
