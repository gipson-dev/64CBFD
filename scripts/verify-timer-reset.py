"""Check the current timer reset, three address folds and its live caller."""
import csv
import hashlib
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.experiments import game_ten_record_reset as timer
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object, emit_padded_assembly
from tools.tests.test_game_ten_record_reset import (
    ResetOracle, TenRecordResetTests, fixture, reference, native_harness, native_command,
)

UNIT = "src/game/generated_CD5A0.c"
OBJECT = "build/" + UNIT + ".o"
LEDGER = GAME / "retail_word_patches.us.csv"


def code(obj):
    text, funcs, refs = parse_object(obj)
    start = funcs[timer.FUNCTION]["value"]
    end = start + funcs[timer.FUNCTION]["size"]
    return text[start:end], {i-start: v for i, v in refs.items() if start <= i < end}


def check_schedule(tmp, obj):
    raw, refs = code(obj)
    fitted, bindings = code(GAME / OBJECT)
    assert hashlib.sha256(raw).hexdigest() == "987d077d095b9342bb7e2bb3e8802539659266bdae9af7fa95b454a2b69972f4"
    assert len(raw) == 184 and len(fitted) == 172 and len(bindings) == 17
    with LEDGER.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == timer.FUNCTION]
    offsets = [int(r["offset"], 0) for r in rows]
    assert len(set(offsets)) == len(rows) == 17
    assert not any(r["insert_after"] for r in rows)
    omissions = [int(r["offset"], 0) for r in rows if r["omit"] == "true"]
    assert omissions == [0x18, 0x3C, 0x44]
    for i in omissions:
        assert raw[i:i+4] == bytes.fromhex("3c010000")
        assert refs[i] == [("R_MIPS_HI16", "D_800D3010")]
    # Compare every unguarded word and relocation at its final offset.
    j = 0
    for i in range(0, len(raw), 4):
        if i in omissions:
            continue
        direct = raw[i:i+4] == fitted[j:j+4] and refs.get(i) == bindings.get(j)
        assert direct == (i not in offsets)
        j += 4
    assert j == len(fitted)
    assert not set(offsets).intersection((0x10, 0x14, 0x34))

    def fit(path):
        return emit_padded_assembly(
            path, GAME / "asm/CD5A0.s", filename="generated_CD5A0",
            word_patches_path=LEDGER, preserve_relocation_order=("func_150A019C",))

    fit(obj)
    blob = obj.read_bytes()
    assert blob.count(raw) == 1
    for offset in offsets:
        bad = bytearray(blob)
        bad[blob.index(raw)+offset+3] ^= 1
        path = tmp / "bad.o"
        path.write_bytes(bad)
        try:
            fit(path)
        except ValueError as exc:
            assert "stale word patch" in str(exc) and f"+0x{offset:X}:" in str(exc), exc
        else:
            raise AssertionError(f"Stale guard at {offset:#x} accepted")

    def bind(body, relocs):
        symbols = {name: int(name[2:], 16) for pairs in relocs.values() for _, name in pairs}
        return list(bound_blob(body, relocs, symbols))

    return bind(raw, refs), bind(fitted, bindings)


def replay(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c" in line and OBJECT + ".compact " in line]
    obj = tmp / "raw.o"
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    raw, fitted = check_schedule(tmp, obj)
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    start = timer.elf_slot_offset(elf, timer.ENTRY, timer.SIZE)
    truth = rom[timer.ROM:timer.ROM+timer.SIZE]
    assert struct.pack(">43I", *fitted) == truth == elf[start:start+timer.SIZE]
    for words in (raw, fitted):
        visited = set()
        for seed, phase in itertools.product(range(256), (0, 8)):
            memory = fixture(seed, phase)
            for repeat in range(2):
                model = ResetOracle(words, memory, phase).run()
                assert model.memory == reference(memory) and not model.calls
                visited.update(model.visits)
                memory = model.memory.copy()
        assert visited == set(range(timer.ENTRY, timer.ENTRY+4*len(words), 4))
    print("1024 resets each on raw and fitted MIPS, all 17 stale controls rejected")

    # Reuse the caller oracle without loading the historical stub checkout.
    case = TenRecordResetTests()
    case.rom = rom
    case.values = {"conker/build/conker.us.elf": elf}
    case.truth = list(struct.unpack(">43I", truth))
    case.words = fitted
    case.receipt = {}
    case.test_05_complete_actual_caller_frame_and_late_reset()
    assert case.receipt["actual_caller_phases"] == 64

    source = (GAME / UNIT).read_text()
    caller = (ROOT / timer.CALLER_SOURCE).read_text()
    lo, hi = timer.function_span(caller, "func_150177F8")
    begin, end = timer.function_span(source, timer.FUNCTION)
    # The current status byte is nested in a union. Update the historical
    # padding corruption control to target the same offset in that union.
    with patch.object(timer, "SELECTED", source[begin:end]), \
            patch.object(timer, "DECLARATIONS", source[:begin]):
        harness = native_harness(caller[lo:hi]).replace("[index].pad1", "[index].flags.bytes.pad1")
    c = tmp / "native.c"
    c.write_text(harness)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "native"
        subprocess.run([*native_command(opt), c, "-o", exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True, timeout=60)
    print("64 caller cases, SDK32 reset and caller tests with ten controls per profile")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        replay(Path(directory))
