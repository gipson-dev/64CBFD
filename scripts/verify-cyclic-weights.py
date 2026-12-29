"""Check the cyclic weight builder in the normal IDO profile of generated_B3020."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_cyclic_weight_profiles_oracle as oracle
from tools.tests.test_game_cyclic_weight_profiles_match import CallerModel, WindowStop, MODE, state
from tools.tests.test_game_projected_packet_draw import native_command

NAME = "func_1508BC20"
ENTRY = 0x1508BC20
SOURCE = "src/game/generated_B3020.c"
OBJECT = "build/" + SOURCE + ".o"


def images(raw, fitted, table):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 756 and refs == bindings and len(refs) == 6
    assert hashlib.sha256(code).hexdigest() == "0c217ff7f1b6e9b4a815df18f18f34ae1778ec06b5723451035769626c564d3a"
    with table.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [172, 184]
    # Only the independent step reload and scratch pointer setup can move.
    assert code[172:176] == output[184:188] and code[184:188] == output[172:176]
    assert struct.unpack_from(">I", code, 168)[0] == 0xE7A60048
    assert struct.unpack_from(">I", code, 220)[0] == 0xC7A80048
    patched = bytearray(code)
    for row in rows:
        i = int(row["offset"], 0)
        assert i not in refs and row["omit"] == "false" and not row["insert_after"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", code, i)[0]
        struct.pack_into(">I", patched, i, int(row["replacement"], 0))
    assert patched == output
    symbols = {"D_8008FD8C": oracle.COUNT, "D_800D23B0": oracle.CONTEXT, "func_150ADA68": oracle.RANDOM}
    programs = [list(bound_blob(blob, refs, symbols)) for blob in (code, output)]
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, count):
        start = elf_slot_offset(elf, address, count*4)
        pos = address - 0x15000000 + 0x2D4B0
        assert elf[start:start+count*4] == rom[pos:pos+count*4]
        return list(struct.unpack_from(f">{count}I", rom, pos))

    assert programs[1] == linked(ENTRY, 189)
    window = linked(0x15089C74, 24)
    assert window[0] == 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)
    return programs, window, dict(zip(range(oracle.RANDOM, oracle.RANDOM+100, 4), linked(oracle.RANDOM, 25)))


def guest(programs, window, rng):
    cases = 0

    def compare(case, phase=0, poison=0xA5, connected=None):
        memory = oracle.fixture(case, poison)
        wanted, calls, stores = oracle.reference(memory, case, poison)
        states = []
        for words in programs:
            model = oracle.WeightModel(words, memory, case, phase, connected=connected).run()
            assert model.calls == calls and oracle.public_stores(model) == stores
            assert oracle.public(model.memory) == oracle.public(wanted)
            states.append(state(model))
        assert states[0] == states[1]

    for case in oracle.cases():
        for phase in (0, 8):
            compare(case, phase)
            cases += 1
    # Seed 0x15D45 produces an inclusive 1.0. The index 16 read belongs
    # only in the emulated guest frame, never in the native harness.
    for n in (1, 4, 16):
        for seed in (0, 1, 0x15D45, 0xFFFFFFFF, 0x100000000):
            for poison in (0, 0xA5):
                compare(oracle.Case(count=n, seed=seed), poison=poison, connected=rng)
    for n in (0, 1, 4, 8):
        for mutation in (0, 1, 4):
            case = oracle.Case(count=n, mutation=mutation)
            memory = oracle.fixture(case)
            wanted, calls, _ = oracle.reference(memory, case)
            base = oracle.read(wanted, oracle.CONTEXT, 4)
            for i in range(5):
                oracle.put(wanted, base+0x1700+i, 0, 1)
            oracle.put(wanted, base+0x16BC, 0x5678, 2)
            for words in programs:
                model = CallerModel(window, memory, case, entry=0x15089C74,
                                    connected=dict(zip(range(ENTRY, ENTRY+756, 4), words)))
                model.r[29] = oracle.STACK-40
                model.r[4] = 0x12345678
                try:
                    model.run()
                except WindowStop:
                    assert model.requested == ("R", MODE, 1)
                else:
                    raise AssertionError("Caller did not reach the mode read")
                assert model.calls == calls and model.caller_args == [()]
                assert oracle.public(model.memory) == oracle.public(wanted)
    print(cases, "guest cases, 30 connected RNG cases and 12 caller windows per stream", flush=True)


def native(tmp, source):
    text = source.read_text()
    start = text.index("void " + NAME + "(void) {")
    body = text[start:text.index("\n}", start)+2]
    corpus = list(oracle.native_cases())
    path, exe = tmp / "weights.c", tmp / "weights"
    for old, new in [("", ""), ("170 / i", "169 / i"),
                     ("value >= 256", "value > 256"), ("weights += 16", "weights += count")]:
        assert not old or body.count(old) == 1
        path.write_text(oracle.native_harness(body.replace(old, new), corpus))
        for opt in (["-O2"] if old else ["-O0", "-O2", "-O3", "ubsan"]):
            flags = native_command("-O2", True) if opt == "ubsan" else native_command(opt)
            subprocess.run(flags + ["-mstackrealign", "-fno-strict-aliasing", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            result = subprocess.run([exe], timeout=20)
            assert result.returncode in ((21, 22, 23) if old else (0,))
    print(len(corpus), "native cases per profile, three mutations rejected")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.normal.compact " in line]
    prep, = [line for line in plan if line.endswith(" > " + cmd[-1])]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "weights.o"
        with (folder / "unit.c").open("wb") as out:
            subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=out, check=True)
        subprocess.run([*cmd[:-2], raw, folder / "unit.c"], cwd=GAME, check=True)
        guest(*images(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv"))
        native(folder, GAME / SOURCE)
