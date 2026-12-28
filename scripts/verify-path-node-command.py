"""Verify direct IDO output and command 0x44 dispatch against the US image."""
import csv
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_path_node_gate_match as historical
from tools.tests import game_path_node_gate_oracle as gate
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
UNIT = "src/game_A28B0.c"


def native(folder):
    source = (GAME / UNIT).read_text()
    start = source.index("void func_1507B974(void) {")
    body = source[start:source.index("\n}", start) + 2]
    # Reuse the SDK32 fixture and replace all nine historical test bodies.
    harness = gate.native_harness(historical.SELECTED)
    controls = {
        "wrong_row": ("[actor->unk13F]", "[actor->unk21E]"),
        "wrong_record": ("actor->unk21E * 8", "actor->unk13F * 8"),
        "wrong_key": ("+ 6))", "+ 4))"),
        "truncate_key": ("*(u16 *)", "(u8)*(u16 *)"),
        "no_selector": ("if (selector != 0)", "if (0)"),
        "or_toggle": ("^= 1", "|= 1"),
        "old_gate": ("if (D_800D1892 != 0)", "if (previous != 0)"),
        "wrong_command": ("func_15075400(D_800D1890)", "func_15075400(D_800D1891)"),
    }
    variants = {"selected": body}
    for name, (old, new) in controls.items():
        assert body.count(old) == 1
        variants[name] = body.replace(old, new)
    variants["old_gate"] = variants["old_gate"].replace(
        "    u8 selector", "    u8 previous = D_800D1892;\n    u8 selector")
    functions = "\n".join(v.replace(gate.F, "test_" + name) for name, v in variants.items())
    code = harness[:harness.index("/* Toggle")] + functions + "\n" + harness[harness.index(" static void reference"):]
    for opt in ("-O0", "-O2", "-O3"):
        exe = folder / "callback"
        subprocess.run([*native_command(opt), "-fno-strict-aliasing", "-x", "c", "-", "-o", exe],
                       input=code, text=True, cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
    print("SDK32 passed 10,368 cases and eight controls at each optimization level.", flush=True)


def dispatcher(window, words):
    start, end = 0x1507BD00, 0x1507BD74
    script, changed = 0xB0000, 0xB1000

    class Caller(gate.Oracle):
        def __init__(self, memory, case, mutate):
            connected = dict(zip(range(gate.ENTRY, gate.ENTRY + 212, 4), words))
            connected[end] = 0
            super().__init__(window, memory, case, entry=start, connected=connected)
            self.mutate = mutate
            self.r[16] = gate.CURRENT
            self.r[17:21] = [gate.SYMS[f"D_800D189{i}"] for i in range(4)]
            self.r[21] = 0x80086730
            self.before = self.r[:]
            self.code = gate.WindowCode(self.code, self)
            self.code.ends = (end,)

        def record_call(self, target):
            if target == gate.ENTRY:
                self.calls.append((target, ()))
                self.events.append(("CALL", target, ()))
            else:
                super().record_call(target)

        def hook(self, target):
            assert target == gate.SYMS["func_15075400"]
            super().hook(target)
            if self.mutate:
                gate.put(self.memory, gate.CURRENT + 0x218, changed)

    count = 0
    for sel, key, compare, flag, mode, phase, mutate, opcode in product(
            (0, 1, 26), (0, 255, 256, 65535), (0, 255), (0, 1, 255),
            (0, 7), (0, 8), (False, True), (0x44, 0xF7, 0xFF)):
        case = gate.Case(sel, 255, 255, 255, key, compare, flag, mode, 0, phase)
        initial = gate.fixture(case)
        gate.put(initial, gate.CURRENT + 0x218, script)
        gate.put(initial, 0x80086840, gate.ENTRY)
        params = bytes((247, compare, flag, 255))
        initial.update(enumerate(bytes([opcode]) + params, script))
        expected, calls = dict(initial), []
        if opcode < 247:
            expected.update(enumerate(params, gate.SYMS["D_800D1890"]))
            expected, calls = gate.reference(expected, case)
            base = changed if mutate and calls else script
            calls.insert(0, (gate.ENTRY, ()))
            gate.put(expected, gate.CURRENT + 0x218, base + 5)
        else:
            gate.put(expected, gate.CURRENT + 0x218, script + 1)
        model = Caller(initial, case, mutate)
        try:
            model.run()
        except gate.WindowBoundary:
            pass
        else:
            raise AssertionError("Dispatcher escaped the 29-word window")
        assert (gate.public(model.memory), model.calls) == (gate.public(expected), calls)
        count += 1
    print("Dispatcher cases", count, flush=True)


def verify(folder):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and obj + ".compact " in line)
    raw, fitted = folder / "raw.o", GAME / obj
    subprocess.run(cmd[:-2] + [raw, UNIT], cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open() as f:
        assert not any(row["function"] == gate.F for row in csv.DictReader(f))
    code, refs = gate.payload(raw, gate.F)
    assert len(code) == 212 and len(refs) == 17
    assert (code, refs) == gate.payload(fitted, gate.F)
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, offset, count):
        pos = historical.elf_slot_offset(elf, address, count * 4)
        assert elf[pos:pos + count * 4] == rom[offset:offset + count * 4]
        return list(struct.unpack_from(f">{count}I", rom, offset))

    gate.o = folder
    words = gate.linked(raw, "raw-linked")
    assert words == linked(gate.ENTRY, 0xA8E24, 53)
    assert struct.unpack_from(">I", rom, 0x22B300)[0] == gate.ENTRY
    native(folder)
    dispatcher(linked(0x1507BD00, 0xA91B0, 29), words)
    seen = set()
    for count, case in enumerate(gate.cases(), 1):
        initial = gate.fixture(case)
        expected, calls = gate.reference(initial, case)
        model = gate.Oracle(words, initial, case).run()
        assert (gate.public(model.memory), model.calls) == (gate.public(expected), calls)
        seen.update(model.visits)
    assert count == 7488 and len(seen) == 53
    print("Guest cases", count, "words reached", len(seen))


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        verify(Path(temp))
