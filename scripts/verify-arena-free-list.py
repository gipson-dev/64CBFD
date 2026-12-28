"""Verify the unguarded US arena initializer and its startup call under WSL."""
import struct
import unittest

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_PC
from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_init_bitmap_allocator_contract import InitBitmapAllocatorContractTests

ENTRY = 0x10003BD0
NAME = "func_10003BD0"
OBJ = "build/src/init_3BD0.c.o"


def guest(body):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x10000)
    cpu.mem_write(ENTRY, body)
    base = 0x800E9D10
    for limit in (0x803F5000, 0x807F5000):
        for seed in range(32):
            # Compare entire windows including untouched globals and heap data.
            globals_ = bytearray((i * 29 + seed) & 255 for i in range(128))
            heap = bytearray((i * 13 + seed) & 255 for i in range(128))
            struct.pack_into(">I", globals_, 0x18, limit)
            # An old head inside the window keeps the missing-head control aligned.
            struct.pack_into(">I", globals_, 0x34, base + 0x30)
            cpu.mem_write(0x38080, bytes(globals_))
            cpu.mem_write(0xE9D00, bytes(heap))
            cpu.reg_write(UC_MIPS_REG_RA, 0x10004000)
            cpu.emu_start(ENTRY, 0x10004000, count=32)
            assert cpu.reg_read(UC_MIPS_REG_PC) == 0x10004000
            struct.pack_into(">4I", globals_, 0x30, *([base] * 4))
            struct.pack_into(">5I", heap, 0x10, 0, 0, limit - base - 0x14, 0, 0)
            assert cpu.mem_read(0x38080, 128) == globals_
            assert cpu.mem_read(0xE9D00, 128) == heap


def native(profile):
    class ArenaTests(InitBitmapAllocatorContractTests):
        @classmethod
        def setUpClass(cls):
            super().setUpClass()
            cls.flags = [profile if flag == "-O2" else flag for flag in cls.flags]

    suite = unittest.defaultTestLoader.loadTestsFromTestCase(ArenaTests)
    result = unittest.TextTestRunner().run(suite)
    assert result.wasSuccessful() and result.testsRun >= 8 and not result.skipped


def verify():
    check_compiler({OBJ: [(NAME, 112, 12)]})
    code, refs = payload(GAME / OBJ, NAME)
    body = struct.pack(">28I", *bound_blob(code, refs))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for address, expected in [(ENTRY, body), (0x1000122C, struct.pack(">I", 0x0C000EF4))]:
        pos = elf_slot_offset(elf, address, len(expected))
        off = address - 0x10000000
        assert elf[pos:pos+len(expected)] == expected == rom[off:off+len(expected)]
    guest(body)
    # Removing any of the four anchor stores must fail the memory comparison.
    for i in (6, 22, 23, 25):
        assert body[4*i] >> 2 == 43
        try:
            guest(body[:4*i] + bytes(4) + body[4*i+4:])
        except AssertionError:
            continue
        raise AssertionError(f"Missing anchor store at word {i} went undetected")
    for profile in ("-O0", "-O2", "-O3"):
        native(profile)
    print("Arena verified: 28 direct words, 12 relocations, 64 guest cases")


if __name__ == "__main__":
    verify()
