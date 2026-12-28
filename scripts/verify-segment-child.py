"""Verify the segment child's literal, register cycle and complete guest buffers."""
import csv
import itertools
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.game_owner_pool import normalized_pools
from tools.tests.game_segment_child_constructor_151c8fcc_guest import SnapshotOracle, g
from tools.tests import game_segment_child_constructor_151c8fcc_native as native

NAME = "func_151C8FCC"
OWNER = "build/src/game/generated_1F4650.c.o"


def native_checks(tmp):
    source = (GAME / "src/game/segment_child.c").read_text()
    declarations, body = source.split("/* Construct a segment child", 1)
    body = body[body.index("u8 *func_151C8FCC"):]
    with patch.object(native.r, "DECLARATIONS", declarations[declarations.index("extern f32"):]):
        header = native.fixture()
    mutations = [("source.width0 = 30.1f", "source.width0 = 0.0f"),
                 ("0x01000000", "0x02000000"), ("descriptor.leaf = leaf", "descriptor.leaf = 0"),
                 ("memcpy(result + 0x170, &ownerValue, 4);", "(void)ownerValue;"),
                 ("1, channel, context);", "1, channel, 0);")]
    variants = [(opt, body, 0) for opt in ("-O0", "-O2", "-O3")]
    # Expected native errors identify width, flags, leaf, owner copy and context.
    for (old, new), error in zip(mutations, (5, 2, 2, 7, 1)):
        assert body.count(old) == 1
        variants.append(("-O2", body.replace(old, new), error))
    # A freestanding i386 entry lacks the normal caller's stack alignment.
    start = "__attribute__((force_align_arg_pointer))" + native.START
    for opt, candidate, expected in variants:
        src, exe = tmp / "segment.c", tmp / "segment"
        src.write_text("\n".join([header, candidate, native.RUN, start]))
        subprocess.run(native.native_command(opt) + ["-fstrict-aliasing", "-fno-inline",
                       "-fno-builtin", "-Wno-unused-variable", "-o", exe, src],
                       cwd=GAME.parent, check=True)
        result = subprocess.run([exe], timeout=60)
        assert result.returncode == expected, (opt, expected, result)
    print("Three native profiles and five rejected mutations")


def guest_checks(retail, raw, helpers):
    for count, case in enumerate(g.cases(), 1):
        expected = g.reference(g.fixture(case), case, False)
        original = SnapshotOracle(retail, case, helpers).run()
        direct = SnapshotOracle(raw, case, helpers).run()
        assert (g.public(direct.memory), direct.r[2]) == (expected[0], expected[4])
        assert direct.calls[0][2:] == expected[1:3]
        assert direct.r[29] == g.STACK + case.phase and direct.f[20:] == direct.initial_fpr[20:]
        assert direct.calls == original.calls and direct.argument_calls == original.argument_calls
    assert count == 2752
    for phase, pattern, alias in itertools.product((0, 8), range(6), range(4)):
        case = g.Case(phase=phase, pattern=pattern, alias=alias)
        original, direct = [SnapshotOracle(words, case, helpers, unsafe_tail=True).run()
                            for words in (retail, raw)]
        assert g.public(original.memory) == g.public(direct.memory)
        assert original.calls == direct.calls and original.argument_calls == direct.argument_calls
        assert g.get(direct.memory, g.OBJECT+0x170) == case.values[0]
    print(count, "guest cases and 48 tail mutations")


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    unit = OWNER + ".segment_child.compact"
    assert plan.count("--literal-object D_800AAC70=" + unit) == 1
    line, = [line for line in plan.splitlines() if " -o " + unit + " " in line]
    args, = [shlex.split(part) for part in line.split("&&") if unit in part]
    assert args[-3:] == ["-o", unit, "src/game/segment_child.c"]
    obj = tmp / "segment.o"
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(code) == len(fitted) == 460 and len(refs) == 8
    assert {i: [(ty, "D_800AAC70" if name == ".rodata" else name)
                for ty, name in items] for i, items in refs.items()} == bindings
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pool, relocs = normalized_pools(obj)[".rodata"]
    assert not relocs and pool == struct.pack(">f", 30.1) + bytes(12)
    assert pool[:4] == rom[0x24f730:0x24f734]
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    # Only rt changes in the immediate, two incoming loads and three color stores.
    rotation = {24: 8, 15: 24, 8: 15}
    positions = (22, 37, 38, 53, 60, 62)
    assert [int(row["offset"], 0) for row in rows] == [4*i for i in positions]
    words = list(struct.unpack(">115I", code))
    for i, row in zip(positions, rows):
        word = words[i]
        assert word == int(row["expected"], 0) and i*4 not in refs
        words[i] = (word & ~0x1f0000) | (rotation[(word >> 16) & 31] << 16)
        assert words[i] == int(row["replacement"], 0)
    assert struct.pack(">115I", *words) == fitted
    symbols = {name: row[1] for _, name, row, _ in g.symbol_rows(elf) if name}
    raw = tuple(g.bound_blob(code, bindings, symbols))
    retail = struct.unpack_from(">115I", rom, 0x1f647c)
    assert tuple(g.bound_blob(fitted, bindings, symbols)) == retail
    jal = struct.pack(">I", 0x0c000000 | (g.ENTRY >> 2 & 0x03ffffff))
    calls = [m.start() for m in re.finditer(re.escape(jal), rom) if m.start() % 4 == 0]
    assert calls == [0x1f525c, 0x1f52a8]
    helpers = {}
    for entry, off, n in [(g.FACTORY, 0x16dc80, 53), (g.COPY, 0x22ec0, 11)]:
        helpers.update(zip(range(entry, entry+n*4, 4), struct.unpack_from(">%dI" % n, rom, off)))
    for entry, off, size in [(g.ENTRY, 0x1f647c, 460), (0x800aac70, 0x24f730, 12),
                             (0x151c756c, 0x1f4a1c, 587*4)]:
        slot = elf_slot_offset(elf, entry, size)
        assert elf[slot:slot+size] == rom[off:off+size], hex(entry)
    native_checks(tmp)
    guest_checks(retail, raw, helpers)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
