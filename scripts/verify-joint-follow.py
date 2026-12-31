"""Compare the joint-follow callback and its dispatch decision with US retail."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_HOOK_CODE, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

OWNER = "build/src/game_18D770.c.o"
JOINT = 0x15160B74
STAGE = 0x15162B28
DISPATCH = 0x15160444
TRANSFORM = 0x15143134


def replay(program, dispatcher, table):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(JOINT, program)
    cpu.mem_write(DISPATCH, dispatcher)
    cpu.mem_write(0x8B104, struct.pack(">I", JOINT))
    cpu.mem_write(0x8B1F8, table)
    callbacks = struct.unpack(">4I", table)
    record, owner, dest, stack = 0x12000, 0x13000, 0x14000, 0x70000
    stop = 0x15160480
    # Use fixed breakpoints so every dispatch can reuse translated blocks.
    def pause(machine, address, size, data):
        machine.emu_stop()

    for address in (TRANSFORM, *callbacks, stop):
        cpu.hook_add(UC_HOOK_CODE, pause, begin=address, end=address)
    for i in range(2048):
        valid = i % 8 >= 2
        kind = i % 256
        tag = i // 8 % 5 - 1
        matrix = 0x20000 if i & 2 else 0
        flags = 0xAF if i & 4 else 0x50
        use_joint = valid and matrix and flags != 0xAF
        coords = (i + .75, -i - .25, 3.5)
        point = (-i - .5, 21.75, i + .25)
        cpu.mem_write(record+15, b"\x05")
        cpu.mem_write(record+20, struct.pack(">IIBB", dest, owner, 17, kind))
        cpu.mem_write(record+44, struct.pack(">b", tag))
        cpu.mem_write(owner, struct.pack(">I", int(i % 8 != 0)))
        cpu.mem_write(owner+59, bytes([18 if i % 8 == 1 else 17]))
        cpu.mem_write(owner+0x74, bytes([flags]))
        cpu.mem_write(owner+0x1D4, struct.pack(">I", matrix))
        cpu.mem_write(owner+20, struct.pack(">3f", *coords))
        expected = struct.pack(">3h", *map(int, point if use_joint else coords)) if valid else b"\xa5"*6
        for indirect in (False, True):
            cpu.mem_write(dest+14, b"\xa5"*6)
            cpu.reg_write(reg.UC_MIPS_REG_A0, record)
            cpu.reg_write(reg.UC_MIPS_REG_V1, 0)
            cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            pc = DISPATCH if indirect else JOINT
            for endpoint in ([TRANSFORM] if use_joint else []) + ([callbacks[tag]] if valid and tag >= 0 else []):
                cpu.emu_start(pc, 0, count=160)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == endpoint
                arg = cpu.reg_read(reg.UC_MIPS_REG_A0)
                if endpoint == TRANSFORM:
                    assert arg == record+32 and cpu.reg_read(reg.UC_MIPS_REG_A2) == matrix+64*kind
                    cpu.mem_write(cpu.reg_read(reg.UC_MIPS_REG_A1), struct.pack(">3f", *point))
                else:
                    assert arg == record and cpu.mem_read(dest+14, 6) == expected
                    cpu.reg_write(reg.UC_MIPS_REG_V0, 0x100 | (i & 1))
                pc = cpu.reg_read(reg.UC_MIPS_REG_RA)
            cpu.emu_start(pc, 0, count=160)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            assert cpu.mem_read(dest+14, 6) == expected
            keep = int(valid and (tag == -1 or i & 1))
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == keep
            if indirect:
                assert cpu.reg_read(reg.UC_MIPS_REG_V1) == 1 - keep


def main():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}

    def linked(pc, size):
        start = elf_slot_offset(elf, pc, size)
        offset = pc - (0x8008B120 - 0x22FBE0 if pc >= 0x80000000 else 0x15000000 - 0x2D4B0)
        data = rom[offset:offset+size]
        assert data == elf[start:start+size]
        return data

    assert linked(0x8008B104, 4) == struct.pack(">I", JOINT)
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(s) for s in plan.splitlines() if "/cc -c " in s and f" -o {OWNER}.compact " in s]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        ledger = list(csv.DictReader(stream))
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "callbacks.o"
        subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
        for pc, count, sites in [(JOINT, 90, [304, 308, 312]), (STAGE, 244, [16, 768])]:
            name = f"func_{pc:08X}"
            raw, refs = payload(obj, name)
            fitted, bindings = payload(GAME / OWNER, name)
            assert len(raw) == len(fitted) == count*4
            assert sites == [i for i in range(0, len(raw), 4)
                             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
            rows = [r for r in ledger if r["function"] == name]
            assert [int(r["offset"], 0) for r in rows] == sites
            for i, row in zip(sites, rows):
                assert row["omit"] == "false" and not row["insert_after"]
                for key, code, table in (("expected", raw, refs), ("replacement", fitted, bindings)):
                    assert int(row[key], 0) == struct.unpack_from(">I", code, i)[0]
                    assert row[key+"_relocations"] == ("|".join(":".join(v) for v in table.get(i, [])) or "-")
            retail = linked(pc, count*4)
            assert struct.pack(f">{count}I", *bound_blob(fitted, bindings, symbols)) == retail
            if pc == JOINT:
                for code in (retail, struct.pack(">90I", *bound_blob(raw, refs, symbols))):
                    replay(code, linked(DISPATCH, 60), linked(0x8008B1F8, 16))
            print(name, count, "words,", len(rows), "guards")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
