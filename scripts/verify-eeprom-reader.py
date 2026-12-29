"""Check the EEPROM page reader with synthetic data only, including its caller delay slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A3,
                                UC_MIPS_REG_PC, UC_MIPS_REG_SP, UC_MIPS_REG_V0, UC_MIPS_REG_V1)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / 'conker'
NAME = 'func_15006590'
OWNER = 'build/src/game_33990.c.o'
ENTRY = 0x15006590
CALLER = 0x1501C678


def guest(code, caller):
    u = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for base in (0, 0x10000000, 0x15000000):
        u.mem_map(base, 0x200000)
    write = u.mem_write
    write(ENTRY, code)
    write(CALLER, caller)

    def provider(cpu, address, size, context):
        high, low, shift = (cpu.reg_read(reg) for reg in
                            (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A3))
        if address in (0x10026800, 0x100268A4):
            x = (high << 32) | low
            x = x >> shift if address == 0x10026800 else x << shift
            cpu.reg_write(UC_MIPS_REG_V0, (x >> 32) & 0xffffffff)
            cpu.reg_write(UC_MIPS_REG_V1, x & 0xffffffff)
        elif address == 0x151DD3A0:
            assert (low, shift) == (page * 16 + 4, 128)
            write(0xBE358, bytes(buf))
        elif address == 0x150064E0:
            write(0x100000, bytes(27))
        calls.append(address)

    for addr in (0x10026800, 0x100268A4, 0x151DD3A0, 0x150064E0,
                 0x10023D20, 0x10022D10, 0x15085710):
        write(addr, struct.pack('>II', 0x03E00008, 0))
        u.hook_add(UC_HOOK_CODE, provider, begin=addr, end=addr)
    write(0xD2E4C, struct.pack('>I', 0x80100000))
    write(0xBE3F0, struct.pack('>I', 0x80110000))
    write(0x110000, bytes([8]) * 69)
    results = []
    for page in range(4):
        for slot in (0, 1, 2, 3, 255):
            for corrupt in (0, 1):
                buf = bytearray([255] * 128)
                buf[2:7] = struct.pack('>BI', slot, 7)
                buf[51:120] = bytes(range(128, 197))
                checksum = 204 + sum(buf[i] << (i & 3) for i in range(2, 128))
                assert checksum > 65535
                buf[:2] = struct.pack('>H', (checksum + corrupt) & 65535)
                write(0xBE3D8, bytes([0x55])*4 + bytes(4))
                write(0xBE3EC, bytes([page]))
                write(0xBE3F8, bytes(48))
                write(0x82BC0, bytes([1]))
                write(0x100000, bytes([9])*27)
                calls = []
                u.reg_write(UC_MIPS_REG_SP, 0x180000)
                u.emu_start(CALLER, CALLER+12, count=40000)
                read = u.mem_read
                assert u.reg_read(UC_MIPS_REG_PC) == CALLER+12
                assert calls.count(0x151DD3A0) == 1 and calls.count(0x150064E0) == corrupt
                assert read(0x82BC0, 1)[0] == (page != 3)
                assert read(0xBE3D8+page, 1)[0] == (slot if slot < 3 and not corrupt else 0x55)
                if corrupt:
                    assert read(0x100000, 27) == bytes([9])*27
                else:
                    assert read(0xC3A60, 552) == struct.pack('>69Q', *range(128, 197))
                    if slot < 3:
                        assert read(0xBE400+16*slot, 7) == struct.pack('>IBBB', 7, 255, 216, page)
                results.append((calls, read(0xBE358, 208), read(0xC3A60, 552),
                                read(0x100000, 27), read(0xD2E60, 9)))
    return results

def native(tmp, live):
    # Use aligned host-order checksum storage. The other fields are byte streams.
    head = live[:live.index('void func_150064E0(void) {')]
    body = live[live.index('typedef struct {\n    s32 time;'):live.index('#undef SAVE_SUMMARY')]
    fixture = r"""
u8 D_800BE358[128] __attribute__((aligned(4))), D_80082BC0, D_800BE3DE, D_800BE3DF, D_800BE3E0;
MenuResetSentinels D_800BE3D8;
s16 D_800BE3DC;
s32 D_800BE3E8;
u32 D_800BE3E4;
struct162 D_800BE3F8;
s64 D_800C3A60[69];
u8 D_800D2E60[9], widths[69], *D_800BE3F0=widths;
static struct102 bitmap;
struct102 *D_800D2E4C=&bitmap;
OSMesgQueue D_800BE900;
static s32 page, corrupt, resets, bad;
void osWritebackDCache(void *p,s32 n) {}
void osInvalDCache(void *p,s32 n) {}
void *func_1502B5C8(s32 *p,u32 n,...) {bad=1;return widths;}
s64 __ll_lshift(s64 a,s64 b) {return (u64)a << b;}
void func_15085710(s16 slot,s16 field,s32 value) {}
void func_150064E0(void) {resets++;}
s32 func_151DD3A0(OSMesgQueue *q,u8 block,u8 *data,s32 size) {
    if (block!=page*16+4 || size!=128 || data!=D_800BE358) bad=1;
    return 0;
}
static int test(void) {
    for (int i=0;i<69;i++) widths[i]=8;
    for (page=0;page<4;page++) for(int slot=0;slot<5;slot++) for(corrupt=0;corrupt<2;corrupt++) {
        u32 sum=204;
        resets=0;
        D_80082BC0=1;
        D_800BE3DC=0;
        for(int i=0;i<48;i++) ((u8 *)&D_800BE3F8)[i]=0;
        for(int i=0;i<4;i++) ((u8 *)&D_800BE3D8)[i]=55;
        for(int i=2;i<128;i++) {
            u8 b=i==2 ? (slot==4 ? 255 : slot) : i<6 ? 0 : i==6 ? 7 : 255;
            D_800BE358[i]=b;
            sum+=b<<(i%4);
        }
        *(u16 *)D_800BE358=(u16)(sum+corrupt);
        func_15006590(page);
        if(bad || resets!=corrupt || D_80082BC0!=(page!=3)) return 1;
        if(((u8 *)&D_800BE3D8)[page]!=(slot<3 && !corrupt ? slot : 55)) return 2;
        if(!corrupt && slot<3 && (SAVE_SUMMARY(slot).generation!=7 ||
           SAVE_SUMMARY(slot).page!=page || SAVE_SUMMARY(slot).progress!=216)) return 3;
        if(!corrupt) for(int i=0;i<69;i++) if(D_800C3A60[i]!=255) return 4;
    }
    return 0;
}
void _start(void) {
    int result=test();
    __asm__ volatile("int $0x80" :: "a"(1), "b"(result) : "memory");
    __builtin_unreachable();
}
"""
    src, exe = tmp / 'native.c', tmp / 'native'
    for old, new, expected in [('', '', 0), ('checksum = 204;', 'checksum = 205;', 1),
                               ('i < 3)', 'i < 2)', 2), ('.page = page;', '.page = page + 1;', 3)]:
        if old:
            assert body.count(old) == 1
        src.write_text(head + body.replace(old, new) + fixture)
        for opt in (['-O2'] if old else ['-O0', '-O2', '-O3']):
            subprocess.run([*native_command(opt), '-fno-strict-aliasing', '-o', exe, src],
                           cwd=ROOT, check=True)
            assert subprocess.run([exe], timeout=15).returncode == expected
    print('40 native cases per profile, three mutations detected')


def verify(tmp):
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert len(rows) == 4
    assert {int(row['offset'], 0) for row in rows} == {0xCC, 0xE8, 0xEC, 0xF8}
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {OWNER}.compact ' in line]
    obj = tmp / 'reader.o'
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fit, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fit) == 1628 and refs == bindings and len(refs) == 60
    assert {i for i in range(0, 1628, 4) if raw[i:i+4] != fit[i:i+4]} == {
        int(row['offset'], 0) for row in rows}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    rom = (GAME / 'conker.us.bin').read_bytes()
    retail, caller = rom[0x33A40:0x3409C], rom[0x49B28:0x49B34]
    for addr, code in ((ENTRY, retail), (CALLER, caller)):
        at = elf_slot_offset(elf, addr, len(code))
        assert elf[at:at+len(code)] == code
    padded = struct.pack('>407I', *bound_blob(fit, bindings, symbols))
    assert retail == padded
    compiled = struct.pack('>407I', *bound_blob(raw, refs, symbols))
    assert guest(compiled, caller) == guest(retail, caller) == guest(padded, caller)
    print('40 caller cases each for raw, retail and fitted code')
    native(tmp, (GAME / cmd[-1]).read_text())


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
