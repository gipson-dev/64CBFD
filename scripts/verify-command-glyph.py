"""Verify the US command glyph lookup from the Make compiler command."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game/generated_6E770.c"
OBJECT = "build/" + SOURCE + ".o"
NAME = "func_15042C40"
ENTRY = 0x15042C40
SIZE = 65 * 4


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {int(row["offset"], 0) for row in csv.DictReader(stream)
                  if row["function"] == NAME}
    if guards.intersection(range(0x34)):
        raise ValueError("The ASCII fold must compile directly")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "glyph.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        raw, refs = payload(target, NAME)

    fitted, bindings = payload(GAME / OBJECT, NAME)
    if len(raw) != SIZE or len(refs) != 8:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, SIZE, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    if delta != guards:
        raise ValueError(f"Guard offsets disagree with the compiler at {sorted(delta ^ guards)}")
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    linked = game[ENTRY - base:ENTRY - base + SIZE]
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + ENTRY - 0x15000000)
        retail = stream.read(SIZE)
    if symbols[NAME] != ENTRY or struct.pack(">65I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    compact = struct.pack(">65I", *bound_blob(raw, refs, symbols))
    for code in (retail, compact):
        exercise(code)
    print(f"{NAME} matches all 65 fitted words with {len(delta)} guards")
    print("Passed 768 cases each for retail and compiler output")


def exercise(code):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
    from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_PC, UC_MIPS_REG_RA,
                                    UC_MIPS_REG_SP, UC_MIPS_REG_V0)

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(ENTRY & ~4095, 4096)
    cpu.mem_write(ENTRY, code)
    cpu.mem_map(0x85000, 4096)  # Physical address of the KSEG0 glyph table
    cpu.mem_map(0x100000, 4096)
    stop = ENTRY + 0x200
    for table in (bytes(range(33, 128)), bytes(range(161, 256)), b"A" * 95):
        cpu.mem_write(0x85930, table)
        for byte in range(256):
            folded = byte - 32 if 97 <= byte <= 122 else byte
            index = table.find(bytes([folded]))
            expected = 96 if byte == 32 else index if index >= 0 else byte
            cpu.reg_write(UC_MIPS_REG_SP, 0x100800)
            cpu.reg_write(UC_MIPS_REG_RA, stop)
            cpu.reg_write(UC_MIPS_REG_A0, 0xABCD0000 | byte)
            cpu.emu_start(ENTRY, stop, count=1024)
            if cpu.reg_read(UC_MIPS_REG_PC) != stop or cpu.reg_read(UC_MIPS_REG_V0) != expected:
                raise ValueError(f"Unexpected glyph for byte {byte:#x}")


if __name__ == "__main__":
    main()
