"""Exercise the launch ABI with modeled actor allocation and effect helpers."""

from itertools import product
from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import (
    UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3, UC_MIPS_REG_PC, UC_MIPS_REG_RA,
    UC_MIPS_REG_S0, UC_MIPS_REG_SP, UC_MIPS_REG_T0, UC_MIPS_REG_T4, UC_MIPS_REG_V0,
)

GAME = Path(__file__).resolve().parents[1] / "conker"
ENTRY = 0x1506C460
CALLS = [0x150641C0, 0x1506D2D0, 0x15073E14, 0x15073E8C, 0x15073F04, 0x150D7888]
ACTORS = 0x800CC2D0
STRIDE = 0x32C
SP = 0x801F0000
ORIGIN = 0x80120000
RETURN = 0x15001000
FREE, REUSE, RELEASE = 0x1505ED34, 0x1505EEB0, 0x15060F28


def compile_launch():
    import csv
    import shlex
    import subprocess
    import tempfile
    from verify_ido_slots import payload
    from tools.pad_generated_object import parse_object
    from tools.experiments.game_actor_classifier_candidates import sections
    from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
    from tools.experiments.game_path_heading_turn_roles import bound_blob

    owner = "src/game_981E0.c"
    obj = "build/" + owner + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    name = "func_1506C460"
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "launch.o"
        subprocess.run([*cmd[:-2], raw, owner], cwd=GAME, check=True)
        code, refs = payload(raw, name)
        start = parse_object(raw)[1][name]["value"]
        pool = sections(raw)[".rodata"][1]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[name] == ENTRY and len(code) == 643 * 4
    fitted, bindings = payload(GAME / obj, name)
    assert len(fitted) == len(code) and len(refs) == len(bindings) == 95
    assert code[:4] == fitted[:4] == bytes.fromhex("27bdff00")
    differences = [i for i in range(0, len(code), 4)
                   if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    assert len(rows) == len(differences) == 267
    for i, row in zip(differences, rows):
        assert int(row["offset"], 0) == i and row["omit"] == "false"
        assert not row["insert_after"] and not row["insert_after_relocations"]
        for key, data, sites in (("expected", code, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, i)[0]
            spec = "|".join(f"{kind}:{symbol}" for kind, symbol in sites.get(i, ()))
            assert row[key + "_relocations"] == (spec or "-")
    rom = (GAME / "conker.us.bin").read_bytes()
    offset = 0x2D4B0 + ENTRY - 0x15000000
    pos = elf_slot_offset(elf, ENTRY, len(code))
    linked = struct.pack(">643I", *bound_blob(fitted, bindings, symbols))
    assert linked == elf[pos:pos+len(code)] == rom[offset:offset+len(code)]
    # The two compiler switch tables contain offsets into the owner's text.
    offsets = sorted(struct.unpack_from(">H", code, i + 2)[0] for i, entries in refs.items()
                     if entries == [("R_MIPS_LO16", ".rodata")])
    assert offsets == [56, 124]
    targets = struct.unpack_from(">33I", pool, offsets[0])
    assert all(start <= target < start + len(code) and target % 4 == 0 for target in targets)
    tables = struct.pack(">33I", *(ENTRY + target - start for target in targets))
    # The 17 model and 16 effect entries are contiguous only in the raw object.
    for addr, data in [(0x80099C4C, tables[:68]), (0x80099C98, tables[68:])]:
        offset = 0x2275E0 + addr - 0x80082B20
        pos = elf_slot_offset(elf, addr, len(data))
        assert data == rom[offset:offset+len(data)] == elf[pos:pos+len(data)]
    words = bound_blob(code, refs, {**symbols, ".rodata": 0x80170000 - offsets[0]})
    return struct.pack(">643I", *words), tables


def verify(image, candidate=None, snapshots=None):
    code = image[0x2D4B0:0x2275E0]
    jal = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    assert [0x15000000 + i for i in range(0, len(code), 4) if code[i:i+4] == jal] == CALLS
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    if candidate is not None:
        cpu.mem_write(ENTRY, candidate[0])
        cpu.mem_write(0x170000, candidate[1])

    def snapshot():
        if snapshots is not None:
            snapshots.append((bytes(cpu.mem_read(ACTORS & 0x1FFFFFFF, 26 * STRIDE)), tuple(calls)))

    def put(addr, fmt, *values):
        cpu.mem_write(addr & 0x1FFFFFFF, struct.pack(">" + fmt, *values))

    def read(addr, fmt):
        raw = cpu.mem_read(addr & 0x1FFFFFFF, struct.calcsize(">" + fmt))
        return struct.unpack(">" + fmt, raw)

    models = {2: 42, 18: 34, 11: 109, 12: 107, 3: 57, 6: 81, 15: 147, 17: 57}
    events = {0: 8, 1: 1, 5: 12, 9: 12, 10: 12, 13: 12, 15: 13}

    def helper(uc, pc, size, data):
        calls.append(pc)
        result = 0
        if pc == FREE:
            result = ACTORS + free_slot * STRIDE
        elif pc == REUSE:
            assert uc.reg_read(UC_MIPS_REG_A0) == 4
            put(uc.reg_read(UC_MIPS_REG_A1), "I", 1)
            result = ACTORS + STRIDE
        elif pc == RELEASE:
            assert uc.reg_read(UC_MIPS_REG_A0) == ACTORS + STRIDE
            assert uc.reg_read(UC_MIPS_REG_A1) == 0
        elif pc == 0x15083568:
            assert uc.reg_read(UC_MIPS_REG_A1) == models.get(command, 80)
        elif pc == 0x1506AC8C:
            assert uc.reg_read(UC_MIPS_REG_A1) == events[command]
        elif pc == 0x1515D480:
            result = 0x80160000 + calls.count(pc) * 64
        elif pc == 0x10003C40:
            result = 0x80130000
        uc.reg_write(UC_MIPS_REG_V0, result)

    # Exercise the actual launcher and its two switches. Disable optional resource
    # records and targeting, and keep external allocation and effects isolated.
    for pc in (FREE, REUSE, RELEASE, 0x1515D440, 0x1515D480, 0x15083568, 0x10003C40,
               0x100226F0, 0x1506AC8C, 0x15158BD0, 0x1514EC1C, 0x10010154):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    put(0x82FA0, "i", -1)
    put(0xD154C, "I", ACTORS)
    put(ORIGIN, "fff", 3.5, -12, 40)
    count = 0
    policies = [([FREE], 0, 25), ([FREE], 4, 24), ([FREE, REUSE, RELEASE], 4, 25),
                ([REUSE, RELEASE], 5, 24)]
    for command, explicit, height, allocate, policy in product(
            range(20), (False, True), (0, 60), (0, 1), range(4)):
        expected, active, free_slot = policies[policy]
        calls = []
        cpu.mem_write(ACTORS & 0x1FFFFFFF, bytes(26 * STRIDE))
        put(0xC3E78, "B", 2)
        put(ACTORS + 25 * STRIDE, "I", 4)  # Slot 25 is outside the active count.
        put(ACTORS + 0x14, "fff", 10, 20, 30)
        for slot in range(1, active + 1):
            put(ACTORS + slot * STRIDE, "I", 4)
        put(SP + 16, "IIffIII", 0x123, command, height, 1.0, ORIGIN if explicit else 0, 1, allocate)
        cpu.reg_write(UC_MIPS_REG_A2, 0)
        cpu.reg_write(UC_MIPS_REG_A3, 0)
        cpu.reg_write(UC_MIPS_REG_RA, RETURN)
        cpu.reg_write(UC_MIPS_REG_SP, SP)
        cpu.reg_write(UC_MIPS_REG_S0, 0x12345678)
        cpu.emu_start(ENTRY, RETURN, count=2000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == RETURN
        assert cpu.reg_read(UC_MIPS_REG_SP) == SP and cpu.reg_read(UC_MIPS_REG_S0) == 0x12345678
        selection = [p for p in calls if p in (FREE, REUSE, RELEASE)]
        assert selection == expected
        assert calls.count(0x15083568) == int(command >= 2)
        assert calls.count(0x1506AC8C) == int(command in events)
        assert calls.count(0x10010154) == int(command == 13)
        assert calls.count(0x10003C40) == calls.count(0x100226F0) == allocate
        actor = ACTORS + (free_slot if policy < 2 else 1) * STRIDE
        assert cpu.reg_read(UC_MIPS_REG_V0) == actor
        assert read(actor, "I") == (4,)
        assert read(actor + 0x83, "B") == (0x23,)
        assert read(actor + 0x124, "B") == (3,)
        assert read(actor + 0x284, "B") == (allocate,)
        assert read(actor + 0x31C, "I") == (0x80130000 if allocate else 0,)
        x, y, z = (3.5, -12, 40) if explicit else (10, 70, 30)
        assert read(actor + 0x14, "fff") == (x, 80 if height else y, z)
        snapshot()
        count += 1
    # Execute the ride caller through its stores, stopping before the next helper.
    def stop_caller(uc, pc, size, data):
        uc.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, stop_caller, begin=0x150D78C0, end=0x150D78C0)
    command = 13
    for alternate in (0, 1):
        calls = []
        free_slot = 8
        actor = ACTORS + free_slot * STRIDE
        cpu.mem_write(ACTORS & 0x1FFFFFFF, bytes(26 * STRIDE))
        cpu.reg_write(UC_MIPS_REG_T0, alternate)
        cpu.reg_write(UC_MIPS_REG_T4, ACTORS)
        stop = 0x150D78C0 if alternate else 0x150D78FC
        cpu.emu_start(0x150D7830, 0x150D78FC, count=2000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == stop and cpu.reg_read(UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(UC_MIPS_REG_V0) == actor
        assert read(actor + 0x83, "B") == (30 + 30 * alternate,)
        assert read(actor + 0x124, "B") == (3,)
        assert read(actor + 0x221, "b") == (-alternate,)
        assert read(actor + 0x284, "B") == (1 - alternate,)
        snapshot()
        count += 1
    # Give each joint a different translation. Both encodings must feed the
    # retail transform the signed attachment offsets in the same order.
    matrices = 0x80140000
    actor = ACTORS + free_slot * STRIDE
    attachments = [
        (-2, -14, 60, 4), (-2, -14, 60, 4), (-1, -22, 77, 9), (0, 0, 0, 2),
        (14, -28, 37, 9), (-4, 23, 201, 3), (0, 0, 0, 2), (0, 0, 0, 0),
        (0, 0, 0, 0), (-4, 23, 201, 3), (-4, 23, 201, 3), (-1, -20, 12, 14),
        (-1, -20, 12, 14), (60, 0, 0, 23), (-40, 0, 0, 23), (48, 148, 74, 0),
        (0, 0, 0, 0), (0, 0, 0, 9), (-1, -22, 77, 9),
    ]

    def launch(command, variant, origin):
        calls.clear()
        cpu.mem_write(ACTORS & 0x1FFFFFFF, bytes(26 * STRIDE))
        put(ACTORS + 0x14, "fff", 0, 20, 0)
        put(ACTORS + 0x1D4, "I", matrices if not origin else 0)
        put(ACTORS + 0x222, "B", 2)
        put(ACTORS + 2 * STRIDE + 0x14, "ffff", 30, 90, 40, 3)
        put(ACTORS + 2 * STRIDE + 0x3C, "f", 5)
        put(SP + 16, "IIffIII", 60, command, 0, 1, origin, variant, 0)
        cpu.reg_write(UC_MIPS_REG_RA, RETURN)
        cpu.reg_write(UC_MIPS_REG_A2, 0x40000000)
        cpu.reg_write(UC_MIPS_REG_A3, 0x40800000)
        # Load 90 degrees and speed 10 in the o32 floating argument registers.
        put(0x15000800, "IIIIII", 0x3C0142B4, 0x44816000, 0x3C014120,
            0x44817000, 0x08000000 | ((ENTRY >> 2) & 0x3FFFFFF), 0)
        cpu.emu_start(0x15000800, RETURN, count=3000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == RETURN
        assert cpu.reg_read(UC_MIPS_REG_V0) == actor and cpu.reg_read(UC_MIPS_REG_SP) == SP

    # The player limit is inclusive. The last returned record controls byte 0x301.
    put(0x82FA0, "i", 3)
    for packed in (0, 1):
        put(0xC3E90, "B", packed)
        for joint in range(24):
            values = (2, 0, 0, 0, 0, -1, 0, 0, 0, 0, 3, 0, joint, 4, -5, 1)
            if packed:
                put(matrices + joint * 64, "16h32x", *values)
            else:
                put(matrices + joint * 64, "16f", *values)
        for command, (x, y, z, joint) in enumerate(attachments):
            launch(command, 1, 0)
            assert read(actor + 0x14, "fff") == (2 * x + joint, 4 - y, 3 * z - 5)
            records = 4 if command >= 2 else 0
            assert calls.count(0x1515D480) == records
            assert read(actor + 0x301, "B") == (int(records > 0),)
            snapshot()
            count += 1
    # Isolate the launcher's aiming policy from target selection and trigonometry.
    put(ORIGIN, "fff", 30, 25, 40)
    put(0xBE616, "B", 1)
    put(0x150484A0, "IIII", 0x3C013F00, 0x44810000, 0x03E00008, 0)

    def aim(uc, pc, size, data):
        calls.append(pc)
        if pc == 0x1505DADC:
            assert uc.reg_read(UC_MIPS_REG_A2) == 0x12
            put(uc.reg_read(UC_MIPS_REG_A1), "H", 0x2468)
            result = selected
        elif pc == 0x1505A630:
            result = 0x1234
        elif pc == 0x150ADA20:
            result = 0x1B03
        else:
            first = calls.count(pc) == 1
            assert uc.reg_read(UC_MIPS_REG_A0) == (0 if first else 5215)
            assert uc.reg_read(UC_MIPS_REG_A1) == (0x41A00000 if first else 0x41200000)
            p, q = read(uc.reg_read(UC_MIPS_REG_SP) + 16, "II")
            put(uc.reg_read(UC_MIPS_REG_A3), "f", 1 if first else 6)
            put(p, "f", 2 if first else 7)
            put(q, "f", 0)
            result = 0
        uc.reg_write(UC_MIPS_REG_V0, result)

    for pc in (0x1505DADC, 0x1505A630, 0x150ADA20, 0x1505A184):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, aim, begin=pc, end=pc)
    for command, selected, variant in product(range(19), (2, 255), (0, 1, 2, 4, 8, 16, 32, 63)):
        launch(command, variant, ORIGIN)
        searches = not (variant & 1) and command not in (4, 5, 9, 10)
        assert calls.count(0x1505DADC) == int(searches)
        heading, horizontal, vertical, gravity = 0, 10, 2, 4
        if searches and selected != 255:
            heading = 0x2468
            vertical = 8 if command in (2, 18) else 14
            gravity = 0
        if variant & 2:
            heading = 0x1234
        if variant & 4:
            vertical = 11
        if variant & 8:
            heading += 3
        if variant & 16:
            heading, horizontal, vertical = 0x1234, 6, -7
        assert read(actor + 0x76, "H") == read(actor + 0x7A, "H") == (heading,)
        assert read(actor + 0x20, "ff") == (vertical, gravity)
        assert read(actor + 0x3C, "f") == (horizontal,)
        assert read(actor + 0x80, "B") == (2 if variant & 32 else 255,)
        assert read(actor + 0x126, "B") == (2 if variant & 32 else 0,)
        snapshot()
        count += 1
    return count


if __name__ == "__main__":
    retail = (GAME / "conker.us.bin").read_bytes()
    expected, actual = [], []
    assert verify(retail, snapshots=expected) == len(expected) == 984
    assert verify(retail, compile_launch(), actual) == len(actual) == 984
    assert actual == expected
    production = []
    assert verify((GAME / "build/conker.us.bin").read_bytes(), snapshots=production) == 984
    assert production == expected
    print("984 launch cases passed for retail, raw IDO and production")
