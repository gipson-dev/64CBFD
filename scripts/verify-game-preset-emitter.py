"""Verify the preset emitter directly from IDO and exercise its request flags."""

import struct

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob


ENTRY = 0x15150400
NAME = "func_15150400"
OBJ = "build/src/game/generated_17CAF0.c.o"


def check_flags(code):
    # Run through the request flag store, stopping before the first RNG call.
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(ENTRY & ~4095, 4096)
    cpu.mem_write(ENTRY, code)
    cpu.mem_map(0x10000, 0x20000)
    status = reg.UC_MIPS_REG_CP0_STATUS
    cpu.reg_write(status, cpu.reg_read(status) | 0x20000000)
    stop = ENTRY + 0x9C
    cpu.hook_add(UC_HOOK_CODE, lambda uc, *_: uc.emu_stop(), begin=stop, end=stop)
    sp = 0x2FF00
    flags = sp - 0xF0 + 0xC0
    for value in range(256):
        cpu.mem_write(0x10058, bytes([value]))
        cpu.mem_write(flags, b"\xff" * 4)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0x10000)
        cpu.emu_start(ENTRY, ENTRY + len(code), count=64)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == ENTRY + 0x9C
        expected = 0x129E9 if value & 1 else 0x121E9
        assert cpu.mem_read(flags, 4) == struct.pack(">I", expected), value


if __name__ == "__main__":
    check_compiler({OBJ: [(NAME, 1036, 19)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    code = struct.pack(">259I", *bound_blob(*payload(GAME / OBJ, NAME), symbols))
    offset = elf_slot_offset(elf, ENTRY, len(code))
    assert code == elf[offset:offset + len(code)] == rom[0x17D8B0:0x17DCBC]
    for site in (0x150C0630, 0x150C07E4):
        offset = elf_slot_offset(elf, site, 4)
        pos = site - 0x15000000 + 0x2D4B0
        call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
        assert elf[offset:offset + 4] == rom[pos:pos + 4] == call
    check_flags(code)
    print("259 words, 19 relocations, both calls and 256 flag inputs verified")
