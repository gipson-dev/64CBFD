"""Verify trail sampler scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_151BC794"
SOURCE = "src/game/generated_1E73B0.c"
OBJECT = "build/" + SOURCE + ".o"


def replay(words, rom):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
    from unicorn import mips_const as reg

    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    pc = 0x151BC794
    vm.mem_map(pc & ~4095, 4096)
    vm.mem_write(pc, struct.pack(">191I", *words))
    vm.mem_map(0x15143000, 4096)
    vm.mem_write(0x15143E64, rom[0x171314:0x171344])
    vm.mem_map(0xA0000, 0x20000)
    vm.mem_write(0xAA848, rom[0x24F308:0x24F310])
    vm.mem_map(0x100000, 0x4000)
    for i in range(128):
        data = bytearray(512)
        struct.pack_into(">II", data, 0x94, 0x100140, 0x1000A0)
        struct.pack_into(">IB", data, 0xA0, 0x1000D0, 7)
        struct.pack_into(">7f", data, 0xA8, 1, 2, 3, (i%16)*0.5, 3, 20, 16400)
        struct.pack_into(">I", data, 0xD0, int(i >= 8))
        data[0x10B] = 6 if 8 <= i < 16 else 7
        struct.pack_into(">3f", data, 0xE4, 1+i%3, 2, 3)
        data[0x25], data[0x2E] = 8, i%8
        vm.mem_write(0x100000, bytes(data))
        vm.mem_write(0xBE9A4, struct.pack(">f", i%3))
        vm.reg_write(reg.UC_MIPS_REG_A0, 0x100000)
        vm.reg_write(reg.UC_MIPS_REG_SP, 0x103000 + (i&1)*8)
        vm.reg_write(reg.UC_MIPS_REG_RA, pc+0x400)
        vm.emu_start(pc, pc+0x400, count=10000)
        assert vm.reg_read(reg.UC_MIPS_REG_PC) == pc+0x400
        assert vm.reg_read(reg.UC_MIPS_REG_V0) == 1
        yield bytes(vm.mem_read(0x100000, 512))


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 764 and refs == bindings and len(refs) == 7
    assert hashlib.sha256(code).hexdigest() == "8671e9c8db75652a85b48d7fdbce167683958cf3469562cf85387ac1303b1856"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 29 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151BC794
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x1E9C44:0x1E9F40]
    assert elf[pos:pos+764] == retail
    truth = struct.unpack(">191I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    assert list(replay(bound_blob(code, refs, symbols), rom)) == list(replay(truth, rom))
    print("128 trail sampler cases passed")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "trail.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, Path(folder))
