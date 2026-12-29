"""Verify trigger volume scheduling from fresh IDO output and US fixtures."""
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

NAME = "func_150A1DA0"
SOURCE = "src/game/generated_CDE80.c"
OBJECT = "build/" + SOURCE + ".o"


def cases():
    for i in range(1024):
        buf = bytearray(512)
        x, y, z = i%17-8, i%11, i%13-6
        struct.pack_into(">3f", buf, 0x14, x, y, z)
        struct.pack_into(">3f", buf, 0x2C, -x, y, -z)
        struct.pack_into(">h", buf, 0xE4, 3)
        struct.pack_into(">f", buf, 0x180, 1)
        turn = (i >> 4) & 3
        sine, cosine = [(0, 1), (1, 0), (-0.6, 0.8), (0.8, 0.6)][turn]
        struct.pack_into(">6hff3B", buf, 416, 0, 1, 0, 5, 8, 4, turn, 0,
                         int(i%41 == 0), i%4, (i >> 6) & 1)
        struct.pack_into(">4f", buf, 452, 0, 1, sine, cosine)
        yield bytes(buf), (i>>2)&1, (i>>3)&1, i%89 == 0


def replay(words, rom):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
    from unicorn import mips_const as reg

    vm = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    pc = 0x150A1DA0
    vm.mem_map(0x150A1000, 0x2000)
    vm.mem_write(pc, struct.pack(">401I", *words))
    vm.mem_map(0x150AD000, 4096)
    vm.mem_write(0x150AD960, rom[0xDAE10:0xDAED0])
    vm.mem_map(0x9F000, 4096)
    vm.mem_write(0x9F644, struct.pack(">f", 0.01))
    vm.mem_map(0x100000, 0x4000)
    for buf, expand, phase, null in cases():
        vm.mem_write(0x100000, buf)
        vm.reg_write(reg.UC_MIPS_REG_A0, 0 if null else 0x100000)
        vm.reg_write(reg.UC_MIPS_REG_A1, 0x100000+416)
        vm.reg_write(reg.UC_MIPS_REG_A2, expand)
        sp = 0x103000 + phase*8
        vm.reg_write(reg.UC_MIPS_REG_SP, sp)
        vm.reg_write(reg.UC_MIPS_REG_RA, pc+0x800)
        vm.emu_start(pc, pc+0x800, count=1000)
        assert vm.reg_read(reg.UC_MIPS_REG_PC) == pc+0x800
        assert vm.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert vm.mem_read(0x100000, 512) == buf
        yield vm.reg_read(reg.UC_MIPS_REG_V0)


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1604 and refs == bindings and len(refs) == 4
    assert hashlib.sha256(code).hexdigest() == "6215146e5504f2b93f35b643e68b014965592c412a26c3d2c2369261a401a18c"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 327 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x150A1DA0
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0xCF250:0xCF894]
    assert elf[pos:pos+1604] == retail
    truth = struct.unpack(">401I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    expected = list(replay(truth, rom))
    assert all(set(expected[i::4]) == {0, 1} for i in range(4))
    assert list(replay(bound_blob(code, refs, symbols), rom)) == expected
    print("1024 trigger volume cases passed")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "trigger.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, Path(folder))
