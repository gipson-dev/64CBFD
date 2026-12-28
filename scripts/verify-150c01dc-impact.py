#!/usr/bin/env python3
"""Compare effect builders' raw and padded schedules against US Game text."""
from collections import Counter
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob


def schedule(obj, name, words, relocations):
    code, refs = payload(obj, name)
    assert len(code) == words * 4 and len(refs) == relocations
    return [(code[i:i+4], tuple(refs.get(i, ()))) for i in range(0, len(code), 4)]


def verify_guard(pair, row, field):
    word, refs = pair
    assert int.from_bytes(word, "big") == int(row[field], 16)
    assert ("+".join(f"{kind}:{symbol}" for kind, symbol in refs) or "-") == row[field + "_relocations"]


def verify(entry, source, words, relocations, limit, recovered, owner=None):
    name = f"func_{entry:08X}"
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "impact.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj,
                        source], cwd=GAME, check=True)
        raw = schedule(GAME / obj, name, words, relocations)
        if entry == 0x151AE984:
            from tools.tests.game_owner_pool import normalized_pools
            pool, refs = normalized_pools(GAME / obj)[".rodata"]
            assert not refs and pool == bytes.fromhex("3DD2F1AB") + bytes(12)
            with (GAME / "conker.us.bin").open("rb") as image:
                image.seek(0x24E84C)
                assert image.read(4) == pool[:4]
            assert [i for i, (_, refs) in enumerate(raw) if any(
                symbol == ".rodata" for _, symbol in refs)] == [1, 4]
            raw = [(word, tuple((kind, "D_800A9D8C" if symbol == ".rodata" else symbol)
                                for kind, symbol in refs)) for word, refs in raw]
        if entry == 0x150DECC0:
            # Nine consecutive floats share the scatter command's literal base.
            pool = Path(temp) / "scatter.bin"
            subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata",
                            GAME / obj, pool], check=True)
            with (GAME / "conker.us.bin").open("rb") as image:
                image.seek(0x2459C4)
                assert pool.read_bytes()[:36] == image.read(36)
            offsets = [int.from_bytes(word[2:], "big") for word, refs in raw
                       if refs == (("R_MIPS_LO16", ".rodata"),)]
            assert offsets == list(range(0, 36, 4))
            raw = [(word, tuple((kind, "D_800A0F04" if symbol == ".rodata" else symbol)
                                for kind, symbol in refs)) for word, refs in raw]
        if entry == 0x150F802C:
            literal = Path(temp) / "extent.bin"
            subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata",
                            GAME / obj, literal], check=True)
            with (GAME / "conker.us.bin").open("rb") as image:
                image.seek(0x24669C)
                assert literal.read_bytes()[:4] == image.read(4) == bytes.fromhex("3CA3D70B")
            assert [i for i, (_, refs) in enumerate(raw) if any(
                symbol == ".rodata" for _, symbol in refs)] == [3, 7]
            raw = [(word, tuple((kind, "D_800A1BDC" if symbol == ".rodata" else symbol)
                                for kind, symbol in refs)) for word, refs in raw]
    padded = GAME / "build" / ((owner or source) + ".o")
    linked = schedule(padded, name, words, relocations)
    if entry in (0x150B06B0, 0x150C0C38):
        assert [refs for _, refs in raw] == [refs for _, refs in linked]
    normalized = raw
    if entry == 0x150C0C38:
        # The saved entry offset must survive the payload copy at sp + 0x60.
        assert raw[277:279] == linked[277:279]
        assert b"".join(word for word, _ in raw[277:279]) == bytes.fromhex("AFA70060 8FA70060")
        # IDO may materialize a second positive zero in f12 for Y and Z.
        if raw[133] != linked[133]:
            assert raw[132:134] == [(bytes.fromhex(op), ()) for op in ("44801000", "44806000")]
            normalized = raw.copy()
            normalized[133] = (bytes(4), ())
            for i in range(143, 157):
                word, refs = raw[i]
                if word in (bytes.fromhex("E7AC00CC"), bytes.fromhex("E7AC00D0")):
                    normalized[i] = (bytes.fromhex("E7A2") + word[2:], refs)
    if entry == 0x151BC370:
        # The frame clock and velocity multiplier exchange f2 and f12.
        normalized = raw.copy()
        for i in (37, 52, 55, 57, 61, 64, 67, 69):
            word, refs = raw[i]
            bits = int.from_bytes(word, "big")
            shift = 6 if i == 52 else 16
            expected_reg = 2 if i in (37, 55, 61, 67) else 12
            assert (bits >> shift) & 31 == expected_reg
            if i == 37:
                assert bits >> 26 == 0x31  # lwc1
            else:
                assert (bits & 0xFFE0003F) == 0x46000002  # mul.s
            normalized[i] = ((bits ^ (14 << shift)).to_bytes(4, "big"), refs)
        assert normalized == linked
        elf = (GAME / "build/conker.us.elf").read_bytes()
        slot = elf_slot_offset(elf, 0x80089B0C, 4)
        assert struct.unpack_from(">I", elf, slot)[0] == entry
    assert Counter(normalized) == Counter(linked)
    with (GAME / "conker.us.bin").open("rb") as image:
        image.seek(0x2D4B0 + entry - 0x15000000)
        expected = struct.unpack(f">{words}I", image.read(words * 4))
    code, refs = payload(padded, name)
    symbols = {"memcpy": 0x10022EC0}
    for bindings in refs.values():
        for _, symbol in bindings:
            if symbol not in symbols:
                symbols[symbol] = int(symbol.split("_")[1], 16)
    assert tuple(bound_blob(code, refs, symbols)) == expected

    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] == name]
    offsets = {int(row["offset"], 16) for row in guards}
    assert len(offsets) == len(guards) <= limit
    assert offsets.isdisjoint(recovered)
    if entry == 0x151BA518:
        # Only the owner ID store, first speed draw and scale setup may move.
        assert offsets == {4*i for i in (*range(183, 190), 192)}
        elf = (GAME / "build/conker.us.elf").read_bytes()
        start = elf_slot_offset(elf, entry, words * 4)
        assert struct.unpack_from(f">{words}I", elf, start) == expected
        caller = elf_slot_offset(elf, 0x1507D930, 20)
        with (GAME / "conker.us.bin").open("rb") as image:
            image.seek(0x2D4B0 + 0x7D930)
            assert elf[caller:caller+20] == image.read(20)
        assert struct.unpack_from(">I", elf, caller+12)[0] == 0x0C000000 | ((entry >> 2) & 0x03FFFFFF)
    if entry == 0x150B06B0:
        # Check the linked body and the two actor-kind branches into the call.
        elf = (GAME / "build/conker.us.elf").read_bytes()
        start = elf_slot_offset(elf, entry, 4 * words)
        assert struct.unpack_from(f">{words}I", elf, start) == expected
        caller = elf_slot_offset(elf, 0x15194E80, 32)
        with (GAME / "conker.us.bin").open("rb") as image:
            image.seek(0x2D4B0 + 0x194E80)
            assert elf[caller:caller+32] == image.read(32)
        assert struct.unpack_from(">II", elf, caller+16) == (
            0x0C000000 | ((entry >> 2) & 0x03FFFFFF), 0x24070001)
    if entry == 0x150C01DC:
        # IDO writes the flags and five bytes before the two shared scales.
        # Retail writes the scales first. No other movement is needed.
        assert linked == raw[:163] + raw[169:171] + raw[163:169] + raw[171:]
        assert raw[169:171] == [(bytes.fromhex(op), ()) for op in ("E7A00088", "E7A0008C")]
    if entry == 0x151C2F48:
        # Six manifest rows move three instructions, shifting the intervening
        # offsets. Check the permutation and the scale spill independently.
        assert raw[7] == linked[7] == (bytes.fromhex("E7A0004C"), ())
        assert raw[23] == linked[23] == (bytes.fromhex("C7A4004C"), ())
        assert offsets == {0x180, 0x210, 0x2B0, 0x2B4, 0x324, 0x328}
        for row in guards:
            verify_guard(raw[int(row["offset"], 16) // 4], row, "expected")
        ordered = raw.copy()
        ordered.insert(97, ordered.pop(132))
        stores = ordered[201:203]
        del ordered[201:203]
        ordered[174:174] = stores
        assert ordered == linked
        print(f"{name}: {words} words, {len(guards)} scheduling rows, {relocations} relocations")
        return
    assert offsets == {4*i for i in range(words) if raw[i] != linked[i]}
    for row in guards:
        i = int(row["offset"], 16) // 4
        verify_guard(raw[i], row, "expected")
        verify_guard(linked[i], row, "replacement")
    print(f"{name}: {words-len(guards)} direct words, {len(guards)} guarded, {relocations} relocations")


if __name__ == "__main__":
    verify(0x151BC370, "src/game/generated_1E73B0.c", 132, 22, 8, set())
    verify(0x151BA518, "src/game/generated_1E73B0.c", 715, 99, 8, range(0, 0x2DC, 4))
    verify(0x150DECC0, "src/game/generated_10C170.c", 413, 57, 0, set())
    verify(0x150C01DC, "src/game/generated_EC420.c", 185, 24, 8, range(0, 0x28C, 4))
    verify(0x150F802C, "src/game/owner_position_effect.c", 100, 6, 0, set(),
           owner="src/game/generated_124920.c")
    verify(0x151AABC4, "src/game/generated_1D6E80.c", 126, 18, 18, range(0x11C, 0x148, 4))
    verify(0x151A4590, "src/game/generated_1D0840.c", 42, 3, 9, {*range(0x3C, 0x6C, 4), 0x80, 0x84})
    verify(0x150AF738, "src/game/generated_DC6B0.c", 22, 1, 0, set())
    verify(0x150B06B0, "src/game/generated_DDB60.c", 236, 47, 0, set())
    verify(0x150C0C38, "src/game/generated_EDE60.c", 344, 19, 17, {0x454, 0x458})
    verify(0x151C2F48, "src/game/generated_1EF500.c", 213, 16, 6, {0x1C, 0x5C})
    verify(0x151AE984, "src/game/generated_1D92F0.c", 76, 11, 0, range(0, 0x130, 4))
