"""Verify the actor contact scan without word guards, including rebased actor slots."""
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

ENTRY = 0x1505D6F0
NAME = 'func_1505D6F0'
OBJ = 'build/src/game_83300.c.o'
SIZE = 251 * 4


def verify(tmp):
    check_compiler({OBJ: [(NAME, SIZE, 17)]})
    fitted, sites = payload(GAME / OBJ, NAME)
    assert sites[140] == [('R_MIPS_HI16', 'D_800CC2D0')]
    assert sites[148] == [('R_MIPS_LO16', 'D_800CC2D0')]
    assert fitted[148:152] == bytes.fromhex('8C42031C')
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    pos = elf_slot_offset(elf, ENTRY, SIZE)
    truth = rom[0x8ABA0:0x8AF8C]
    assert elf[pos:pos+SIZE] == truth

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

    asm = (GAME / 'asm/nonmatchings/game_83300/func_1505D6F0.s').read_text()
    retail = assemble('retail', '.include "macro.inc"\n.set noat\n.set noreorder\n.set gp=64\n.text\n'+asm+'\n')
    final = isolate('compiler', fitted, sites)
    script = tmp / 'layout.ld'
    script.write_text('SECTIONS { .text 0x1505D6F0 : SUBALIGN(4) { *(.text) } }\n')

    def link(obj, base, size):
        symbols = subprocess.check_output(['mips-linux-gnu-nm', '-u', obj], text=True)
        cmd = ['mips-linux-gnu-ld', '-m', 'elf32btsmip', '-T', script, '-e', NAME]
        for line in symbols.splitlines():
            name = line.split()[-1]
            address = int(name.split('_')[-1], 16)
            if address in (0x800CC2D0, 0x800CC5EC):
                address += base - 0x800CC2D0
            cmd.append(f'--defsym={name}=0x{address:X}')
        subprocess.run([*cmd, '-o', tmp/'linked', obj], check=True)
        subprocess.run(['mips-linux-gnu-objcopy', '-O', 'binary', '-j', '.text',
                        tmp/'linked', tmp/'image'], check=True)
        return (tmp/'image').read_bytes()[:size]

    # The state pointer at +0x31C can carry into the signed high half.
    for base in (0x800CC2D0, 0x80107CE0, 0x80107CE4, 0x80107FFC, 0x80108000, 0x8010FFFC):
        rebuilt = link(final, base, SIZE)
        assert rebuilt == link(retail, base, SIZE), hex(base)
        if base == 0x800CC2D0:
            assert rebuilt == truth
    print('251 compiler words, 17 relocation sites, six layouts and zero guards.')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
