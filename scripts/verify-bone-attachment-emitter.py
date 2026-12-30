"""Verify bone attachment emitter scheduling from fresh IDO output and US fixtures."""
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

NAME = "func_15190898"
SOURCE = "src/game/generated_1BA1D0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1796 and len(refs) == len(bindings) == 36
    assert hashlib.sha256(code).hexdigest() == "8dbdfdcd2237896abaf6b0e545af64a7833216eabc5c5412ad7f4d447a6fbd2f"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 218 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15190898
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x1BDD48:0x1BE44C]
    assert elf[pos:pos+1796] == retail
    truth = struct.unpack(">449I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    callback = elf_slot_offset(elf, 0x8008BB28, 4)
    assert elf[callback:callback+4] == rom[0x2305E8:0x2305EC] == struct.pack(">I", symbols[NAME])
    candidate = runner(struct.pack(">449I", *bound_blob(code, refs, symbols)))
    reference = runner(retail)
    seen = set()
    for case in range(1024):
        expected = reference(case)
        assert candidate(case) == expected, case
        seen.update(pc for pc in expected[0] if isinstance(pc, int))
    assert seen == set(HELPERS), seen
    print("449 words, 218 guards, 1024 paired attachment emitter cases passed")


HELPERS = (0x1513D524, 0x15143134, 0x1513F680, 0x150ADA20, 0x1504715C,
           0x1516972C, 0x10022EC0, 0x151491F4)


def runner(code):
    """Model creation, transforms, detach, random draws, ground, disposal, copy and fallback."""
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_SP, UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_V0

    entry = 0x15190898
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for base in (0, 0x10000000, 0x15000000):
        cpu.mem_map(base, 0x200000)
    cpu.mem_write(entry, code)
    initial = cpu.context_save()
    calls = []

    def put(addr, fmt, *values):
        cpu.mem_write(addr, struct.pack(">" + fmt, *values))

    def helper(u, pc, size, ctx):
        nonlocal random, born
        src, dst, count = [u.reg_read(UC_MIPS_REG_A0 + i) & 0x1fffffff for i in range(3)]
        result = 0
        calls.append(pc)
        if pc == 0x15143134:
            calls.append((src, dst, count))
            u.mem_write(dst, bytes(u.mem_read(src, 12)))
        elif pc == 0x150ADA20:
            random = (random * 1664525 + 1013904223) & 0xffffffff
            result = random
        elif pc == 0x1513D524:
            calls.append(bytes(u.mem_read(src, 70)))
            if success:
                result = 0x80120000 + born * 512
                born += 1
        elif pc == 0x1504715C:
            u.mem_write(src, bytes(range(36)))
        elif pc == 0x151491F4 and success:
            result = 0x80122000
        elif pc == 0x10022EC0:
            assert count in (12, 96)
            u.mem_write(src, bytes(u.mem_read(dst, count)))
            result = u.reg_read(UC_MIPS_REG_A0)
        u.reg_write(UC_MIPS_REG_V0, result)

    for pc in HELPERS:
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)

    random = born = success = 0

    def tick(case):
        nonlocal random, born, success
        calls.clear()
        cpu.context_restore(initial)
        random, born, success = case, 0, case & 1
        n = 1 + (case // 2) % 6
        live = (case // 6) % (n + 1)
        # Modes 0 to 2 exercise mixed slots. Then reject by height, omit bones,
        # mismatch the tag, expire the emitter or mark the parent inactive.
        mode = case // 128 % 8
        cpu.mem_write(0x100000, bytes(0x4000))
        cpu.mem_write(0x120000, bytes(0x2100))
        cpu.mem_write(0x17fe00, bytes([case & 255]) * 512)
        put(0xbe9e4, "I", 1)
        put(0xbe9a4, "ff", 1, 0.5)
        put(0x8fa70, "IIIfIhh", 0, n, 0x80103000, 1, n, 20, 5)
        put(0x100010, "IBxhBxxxfII", 0x80101000, int(mode == 5), 0,
            int(mode == 6), 1 + case % 4, live, 0x80102000)
        put(0x101000, "I", int(mode != 7))
        put(0x101118, "f", 15 if mode == 3 else 0)
        put(0x1011d4, "I", 0 if mode == 4 else 0x80110000)
        for j in range(n):
            put(0x103000 + j * 16, "fffI", j + 3, 12, j + 5, 0)
            if j < live:
                put(0x102000 + j * 12, "Ii", 0x80121000 + j * 512, (case + j) % 3)
        cpu.reg_write(UC_MIPS_REG_A0, 0x80100000)
        cpu.reg_write(UC_MIPS_REG_RA, entry + 4096)
        cpu.reg_write(UC_MIPS_REG_SP, 0x180000)
        cpu.emu_start(entry, entry + 4096, count=10000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == entry + 4096
        assert cpu.reg_read(UC_MIPS_REG_SP) == 0x180000
        return tuple(calls), cpu.mem_read(0x100000, 0x4000), cpu.mem_read(0x120000, 0x2100)

    return tick


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "emitter.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
