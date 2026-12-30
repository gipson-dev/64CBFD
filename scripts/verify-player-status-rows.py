"""Verify player status row scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_151E966C"
SOURCE = "src/game/generated_215960.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1708 and refs == bindings and len(refs) == 32
    assert hashlib.sha256(code).hexdigest() == "0b53744f20bfecd988f18f3082cde9a94debe72c527d9d5c1ed9f37cf772316f"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 5 and [int(r["offset"], 0) for r in rows] == changed
    # These loads and additions move within their respective groups.
    assert changed == [4 * i for i in (245, 246, 247, 250, 251)]
    for start, stop in ((245, 248), (250, 252)):
        positions = range(4 * start, 4 * stop, 4)
        assert sorted(code[i:i+4] for i in positions) == sorted(output[i:i+4] for i in positions)
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151E966C
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x216B1C:0x2171C8]
    assert elf[pos:pos+1708] == retail
    truth = struct.unpack(">427I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    for offset in (0x216524, 0x21826C):
        caller = elf_slot_offset(elf, offset - 0x2D4B0 + 0x15000000, 8)
        assert elf[caller:caller+8] == rom[offset:offset+8]
        assert struct.unpack_from(">I", rom, offset)[0] == 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    candidate = runner(struct.pack(">427I", *bound_blob(code, refs, symbols)))
    reference = runner(retail)
    for case in CASES:
        assert candidate(case) == reference(case), case
    print(f"427 words, 5 guards, {len(CASES)} paired status row cases passed")


ENTRY = 0x151E966C
DISPLAY = 0x120000
STACK = 0x180000
TEXTURE, COUNT, DRAW = 0x1510D0EC, 0x150859AC, 0x151E86E4
CASES = list(itertools.product(range(5), (0, 3, 6), (-1, 1), (0, 1), (0, 1),
                               (0, 5, 15), (0, 0xD14, 0xD17)))


def runner(code):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_SP, UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_V0

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    initial = cpu.context_save()
    visible = failure = 0
    calls = []

    def helper(u, pc, size, data):
        args = [u.reg_read(UC_MIPS_REG_A0 + i) for i in range(4)]
        if pc == TEXTURE:
            calls.append((pc, *args))
            value = 0x80000000 if args[0] == failure else 0x400000
        elif pc == COUNT:
            player, field = args[:2]
            calls.append((pc, player, field))
            assert player < 4 and field in (3, 6)
            value = (visible >> player) & 1 if field == 3 else player + 1
        else:
            sp = u.reg_read(UC_MIPS_REG_SP)
            args.extend(struct.unpack(">6I", u.mem_read(sp + 16, 24)))
            calls.append((pc, args[0] - DISPLAY, *args[1:]))
            value = args[0] + 8
        u.reg_write(UC_MIPS_REG_V0, value)

    for pc in (TEXTURE, COUNT, DRAW):
        cpu.mem_write(pc, struct.pack(">II", 0x03E00008, 0))
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)

    def run(case):
        nonlocal visible, failure
        rows, boxes, selected, load, refresh, visible, failure = case
        calls.clear()
        cpu.context_restore(initial)
        cpu.mem_write(DISPLAY, bytes(2048))
        cpu.mem_write(0xE0BB0, bytes([rows]))
        cpu.mem_write(0x87268, bytes([boxes]))
        cpu.mem_write(0x8FD8C, b"\x04")
        cpu.mem_write(0xE0C00, bytes(range(4)))
        cpu.mem_write(0xABA90, bytes(range(16)))
        cpu.mem_write(0xE0AA0, struct.pack(">4h", 3, 2, 1, 0))
        cpu.mem_write(STACK + 16, struct.pack(">I", refresh))
        for i, value in enumerate((DISPLAY, 160, selected, load)):
            cpu.reg_write(UC_MIPS_REG_A0 + i, value & 0xFFFFFFFF)
        cpu.reg_write(UC_MIPS_REG_SP, STACK)
        cpu.reg_write(UC_MIPS_REG_RA, ENTRY + 4096)
        cpu.emu_start(ENTRY, ENTRY + 4096, count=10000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == ENTRY + 4096
        assert cpu.reg_read(UC_MIPS_REG_SP) == STACK
        length = cpu.reg_read(UC_MIPS_REG_V0) - DISPLAY
        assert 0 <= length <= 2048 and length % 8 == 0
        return (tuple(calls), length, struct.unpack(">4h", cpu.mem_read(0xE0AA0, 8)),
                struct.unpack(">512I", cpu.mem_read(DISPLAY, 2048)))

    return run


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "rows.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
