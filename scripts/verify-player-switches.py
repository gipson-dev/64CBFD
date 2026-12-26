"""Check the linked actor effects, player animation and status switch tables."""

import csv
import itertools
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.experiments.game_paired_ground_constructor_match import payload
from tools.pad_generated_object import parse_object

# Owner, entry, byte size, relocation sites, table symbol, entries including the neighboring getter.
SWITCHES = [
    ("game/generated_1F4650", 0x151C9BA0, 584, 24, "jtbl_800AADBC", 51),
    ("game/generated_AC030", 0x1507F640, 1516, 37, "jtbl_8009BBFC_game", 64),
    ("game/generated_B21B0", 0x15085710, 668, 34, "jtbl_8009D970", 19),
    ("game_36680", 0x15009334, 676, 28, "jtbl_80095B78_game", 16),
    ("game/generated_173D40", 0x15146970, 296, 10, "jtbl_800A56E4_game", 9),
    ("game/generated_1ED0F0", 0x151C1D5C, 604, 3, "D_800AA9C4", 0),
]


def table(p, symbol):
    """Read the compact big-endian ELF32 table and its R_MIPS_32 text relocations."""
    blob = p.read_bytes()
    off = struct.unpack_from(">I", blob, 32)[0]
    step, n, idx = struct.unpack_from(">HHH", blob, 46)
    sections = [struct.unpack_from(">10I", blob, off + i * step) for i in range(n)]

    def get(row):
        return blob[row[4] : row[4] + row[5]]

    names = get(sections[idx])
    byname = {names[r[0] :].split(b"\0", 1)[0].decode(): r for r in sections}
    data = get(byname[".rodata"])
    rel = byname[".rel.rodata"]
    sym = get(sections[rel[6]])
    dests = []
    for addr, info in struct.iter_unpack(">II", get(rel)):
        _, value, _, typ, _, section = struct.unpack_from(
            ">IIIBBH", sym, (info >> 8) * 16
        )
        assert (
            sections[section] == byname[".text"]
            and info & 255 == 2
            and addr == 4 * len(dests)
        )
        dests.append(value + struct.unpack_from(">I", data, addr)[0])
    tail = data[len(dests) * 4 :]
    if symbol == "jtbl_800AADBC":
        # Three lens sample constants follow this table in the compact object.
        assert tail == bytes.fromhex("3f2b580b 3daaaaab 3daaaaab 00000000 00000000")
    else:
        assert not any(tail)
    return dests


def verify_tables(game_data):
    with (GAME / "retail_word_patches.us.csv").open() as fp:
        guarded = {r["function"] for r in csv.DictReader(fp)}
    for owner, pc, size, count, symbol, n in SWITCHES:
        k = f"func_{pc:08X}"
        assert k not in guarded
        obj = f"build/src/{owner}.c.o"
        plan = subprocess.check_output(
            ["make", "-Bn", obj], cwd=GAME, text=True
        ).splitlines()
        args = shlex.split(
            next(l for l in plan if "/cc -c " in l and f" -o {obj}.compact " in l)
        )
        with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
            raw = Path(tmp) / "raw.o"
            subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
            code, refs = payload(raw, k)
            assert len(code) == size and len(refs) == count
            # Only the name of the read-only data symbol changes during padding.
            pairs = [
                kind
                for entries in refs.values()
                for kind, name in entries
                if name == ".rodata"
            ]
            assert sorted(pairs) == ["R_MIPS_HI16", "R_MIPS_LO16"]
            rebound = {
                i: [
                    (kind, symbol if name == ".rodata" else name)
                    for kind, name in entries
                ]
                for i, entries in refs.items()
            }
            assert (code, rebound) == payload(GAME / obj, k)
            if n == 0:
                pool = Path(tmp) / "step.bin"
                subprocess.run(
                    ["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", raw, pool],
                    check=True,
                )
                start = int(symbol[2:], 16) - 0x80082B20
                assert pool.read_bytes() == struct.pack(">f", 0.1) + bytes(12)
                assert pool.read_bytes()[:4] == game_data[start : start + 4]
                print(k, "crossing step verified")
                continue
            base = parse_object(raw)[1][k]["value"]
            addresses = [pc + offset - base for offset in table(raw, symbol)]
            start = int(symbol[5:13], 16) - 0x80082B20
            assert len(addresses) == n
            assert tuple(addresses) == struct.unpack_from(f">{n}I", game_data, start)
            print(k, n, "table entries verified")


def updated(old, field, value, mode, first, second):
    data = bytearray(old)
    word = int.from_bytes(data[16:20], "big")

    def signed_byte(n):
        return ((n + 128) & 255) - 128

    if field in (0, 1, 9, 10, 11):
        offset = {0: 4, 1: 8, 9: 16, 10: 16, 11: 16}[field]
        if field == 10:
            value = word if first and second else word + value
        if field == 11:
            value = (word - value) & 0xFFFFFFFF
            if value >= 0x80000000:
                value = 0
        data[offset : offset + 4] = (value & 0xFFFFFFFF).to_bytes(4, "big")
    elif field == 2:
        data[12] = 6 if mode & 1 else value & 255
    elif field == 3:
        data[12] = min(100, signed_byte(data[12] + value)) & 255
    elif field == 4 and not mode & 1:
        data[12] = (data[12] - value) & 255
    elif field == 5:
        data[13] = value & 255
    elif field == 6:
        data[13] = min(99, signed_byte(data[13] + value)) & 255
    elif field == 7:
        data[13] = max(0, signed_byte(data[13] - value))
    elif field == 8:
        data[14] = value & 255
    return data


def guest(text, game_data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, game_data)
    start = 0xD2138
    count = 0
    for slot, field, flags, value in itertools.product(
        [-1, 0, 1, 254, 255],
        range(-1, 13),
        range(8),
        [0, 1, 99, 128, 0x80000000, 0xFFFFFFFF],
    ):
        mode, first, second = flags & 1, (flags >> 1) & 1, flags >> 2
        cpu.mem_write(0x8FDBC, struct.pack(">H", mode))
        cpu.mem_write(0xBE616, bytes([first]))
        cpu.mem_write(0xE0C20, bytes([second]))
        offset = start + slot * 28
        initial = bytes(range(28))
        guard = b"!" * 28
        cpu.mem_write(offset - 28, guard + initial + guard)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x100000)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x180000)
        for i, arg in enumerate(
            [0x12340000 | (slot & 65535), 0x98760000 | (field & 65535), value]
        ):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, arg)
        cpu.emu_start(0x15085710, 0x100000, count=100)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x100000
        expected = (
            updated(initial, field, value, mode, first, second)
            if slot < 255
            else initial
        )
        assert cpu.mem_read(offset - 28, 84) == guard + expected + guard, (
            slot,
            field,
            flags,
            value,
        )
        count += 1
    print(count, "status updates and adjacent record checks")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler({"build/src/game_3E890.c.o": [("func_1501175C", 796, 26)]})
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    verify_tables(data)
    guest(text, data)
