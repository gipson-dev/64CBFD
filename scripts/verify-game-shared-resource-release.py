"""Check shared actor resource cleanup against the retail caller and table layouts."""
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_SP, UC_MIPS_REG_PC, UC_MIPS_REG_S1

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

ENTRY, CALL = 0x15084558, 0x15060F6C
NAME = 'func_15084558'
OBJ = 'build/src/game/generated_AEB40.c.o'


def exercise(code, caller):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x10004000, 4096)
    cpu.mem_map(0x15060000, 4096)
    cpu.mem_map(0x15084000, 4096)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(CALL, caller)
    actor = 0x800CC2D0
    primary, secondary = 0x800D1588, 0x800D1C90
    extras = (0x800C5C08, 0x800C6070, 0x800C6360)
    ids, other = 0x81000, 0x81100
    snapshots = hashlib.sha256()
    def write(addr, data):
        cpu.mem_write(addr & 0x1FFFFFFF, data)

    def word(addr, value):
        write(addr, struct.pack('>I', value))

    def snapshot(fn, a, b):
        data = struct.pack('>III', fn, a, b)
        for addr, size in [(primary, 748), (secondary, 36), *[(p+20, 4) for p in extras]]:
            data += cpu.mem_read(addr & 0x1FFFFFFF, size)
        snapshots.update(struct.pack('<202I', *struct.unpack('>202I', data)))

    def helper(uc, pc, size, user):
        snapshot(pc, uc.reg_read(UC_MIPS_REG_A0),
                 uc.reg_read(UC_MIPS_REG_A1) if pc == 0x100043B4 else 0)

    for addr in (0x1508434C, 0x100043B4, 0x10004074):
        write(addr, bytes.fromhex('03e0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, helper, begin=addr, end=addr)
    write(ids, bytes([0, 1, 2, 3, 4, 6, 7]))
    stack = 0x803FF000
    for k in range(512):
        for j in (0, 1, 2, 3, 24):
            ptr = actor + 812*j
            word(ptr, 1)
            write(ptr+4, bytes([255 if j == 0 or (j == 3 and k == 0) else 5,
                                2 if j == 1 else 1]))
            word(ptr+0x2C4, ids if j == 3 else other)
            write(ptr+0x2C9, bytes([k%7 if j == 3 else 0 if j == 2 else k//4%4]))
        write(other, bytes([1, 1, 1] if k >= 256 else [k%4, 8, 7]))
        for j in range(9):
            zero = (k >= 256 and j == 1) or (k & 1 and j == 2)
            word(primary+4*j, 0 if zero else 0x500010+256*(1 if j == 8 else j))
            word(secondary+4*j, 0 if k & 2 and j == 1 else 0x600010+256*(2 if j == 8 else j))
            word(0x800D19A0+4*j, 0 if (j == 5 and k == 1) or (j == 0 and k & 4) else 1)
        for j in (11, 12, 13, 14, 186):
            word(primary+4*j, 0x500010)
        for j, addr in enumerate(extras):
            word(addr+20, 0 if k & (32 << j) else 0x700000+256*j)
        cpu.reg_write(UC_MIPS_REG_SP, stack)
        cpu.reg_write(UC_MIPS_REG_S1, actor+812*3)
        cpu.emu_start(CALL, CALL+8, count=100000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == CALL+8 and cpu.reg_read(UC_MIPS_REG_SP) == stack
        assert cpu.reg_read(UC_MIPS_REG_S1) == actor+812*3
        snapshot(0, 0, 0)
    assert snapshots.hexdigest() == '2b9fd27e781441c96929bff4bf821d37aad4689a1144a761436bf398bb687a7a', snapshots.hexdigest()


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines()
                            if '/cc -c ' in line and f' -o {OBJ}.compact ' in line))
    raw = tmp / 'raw.o'
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, sites = payload(GAME / OBJ, NAME)
    assert len(code) == 1092 and len(fitted) == 1096 and len(refs) == 40
    # The NOP inserted after the secondary pointer test moves later sites.
    assert list(sites.items()) == [(pc + (4 if pc > 0x368 else 0), pairs)
                                   for pc, pairs in refs.items()]
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 1096)
    truth = rom[0xB1A08:0xB1E50]
    assert elf[pos:pos+1096] == truth
    caller = rom[0x8E41C:0x8E424]
    offset = elf_slot_offset(elf, CALL, 8)
    assert elf[offset:offset+8] == caller

    def assemble(label, text):
        obj = tmp / (label + '.o')
        subprocess.run(['mips-linux-gnu-as', '-EB', '-march=vr4300', '-I', GAME / 'include',
                        '-o', obj, '-'], input=text, check=True, text=True)
        return obj

    def isolate(label, data, relocations):
        lines = ['.text', '.globl '+NAME, '.type '+NAME+', @function', NAME+':']
        for pc, entries in relocations.items():
            for kind, symbol in entries:
                lines.append(f'.reloc .+{pc}, {kind}, {symbol}')
        lines.extend(f'.word 0x{word:08x}' for word, in struct.iter_unpack('>I', data))
        lines.append(f'.size {NAME}, .-{NAME}')
        return assemble(label, '\n'.join(lines)+'\n')

    asm = (GAME / 'asm/AEB40.s').read_text()
    end = 'endlabel ' + NAME
    retail = assemble('retail', asm.split('glabel ', 1)[0] +
                      asm[asm.index('glabel '+NAME):asm.index(end)+len(end)] + '\n')
    final = isolate('final', fitted, sites)
    original = isolate('compiler', code, refs)

    script = tmp / 'layout.ld'
    script.write_text('SECTIONS { .text 0x15084558 : SUBALIGN(4) { *(.text) } }\n')

    def link(obj, base, size):
        symbols = subprocess.check_output(['mips-linux-gnu-nm', '-u', obj], text=True)
        cmd = ['mips-linux-gnu-ld', '-m', 'elf32btsmip', '-T', script, '-e', NAME]
        for line in symbols.splitlines():
            name = line.split()[-1]
            address = int(name.split('_')[-1], 16)
            if 0x800D1588 <= address <= 0x800D1874:
                address += base - 0x800D1588
            cmd.append(f'--defsym={name}=0x{address:X}')
        subprocess.run([*cmd, '-o', tmp/'linked', obj], check=True)
        subprocess.run(['mips-linux-gnu-objcopy', '-O', 'binary', '-j', '.text',
                        tmp/'linked', tmp/'image'], check=True)
        return (tmp/'image').read_bytes()[:size]

    for base in (0x800D1588, 0x80107FFC, 0x80107FF8, 0x80107FF4, 0x80107D14,
                 0x80108000, 0x8010FFFC, 0x80100000, 0x80107D10):
        rebuilt = link(final, base, 1096)
        assert rebuilt == link(retail, base, 1096), hex(base)
        if base == 0x800D1588:
            assert rebuilt == truth
            for image in (truth, link(original, base, 1092), rebuilt):
                exercise(image, caller)
    subprocess.run([sys.executable, '-B', '-m', 'unittest', 'tools.tests.test_game_shared_resources',
                    'tools.tests.test_pad_c_relocation_order'], cwd=GAME.parent, check=True)
    print('Passed 9 layouts and 512 caller cases each for retail, raw and padded code.')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
