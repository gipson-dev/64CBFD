"""Check the randomized particle packet schedule and its four indirect callers."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_randomized_short_packet_151a0c0c_callers as callers
from tools.tests import game_randomized_short_packet_151a0c0c_oracle as guest
from tools.tests import game_randomized_short_packet_151a0c0c_proof as proof

NAME = "func_151A0C0C"
ENTRY = 0x151A0C0C
SOURCE = "src/game/generated_1CC440.c"
OBJ = "build/" + SOURCE + ".o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if line.endswith(" " + SOURCE) and "/cc -c " in line]
    obj = tmp / "packet.o"
    subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert len(raw) == 560 and len(fitted) == 564 and len(refs) == len(bindings) == 20
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff80")
    # The inserted register copy precedes these three direct byte stores.
    assert raw[416:428] == fitted[420:432] == bytes.fromhex("a3a40074 a3a40075 a3a40076")
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [r for r in csv.DictReader(f) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [
        i for i in range(0, 560, 4) if i not in (416, 420, 424)]
    for row in rows:
        pos = int(row["offset"], 0)
        assert row["omit"] == "false"
        assert (row["insert_after"], row["insert_after_relocations"]) == (
            ("0x01002825", "-") if pos == 356 else ("", ""))
        for key, data, table, off in (("expected", raw, refs, pos),
                                     ("replacement", fitted, bindings, pos + 4*(pos > 356))):
            assert struct.unpack_from(">I", data, off)[0] == int(row[key], 0)
            assert row[key+"_relocations"] == ("+".join(k+":"+v for k, v in table.get(off, [])) or "-")
    assert fitted[360:364] == bytes.fromhex("01002825")
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    rom = (GAME / "conker.us.bin").read_bytes()
    offset = elf_slot_offset(elf, ENTRY, 564)
    retail = list(struct.unpack_from(">141I", rom, 0x1CE0BC))
    assert struct.pack(">141I", *retail) == elf[offset:offset+564]
    assert retail == list(bound_blob(fitted, bindings, symbols))
    compiled = list(bound_blob(raw, refs, symbols))
    literals = {addr: struct.unpack_from(">I", elf, elf_slot_offset(elf, addr, 4))[0]
                for addr in (0x800A8D14, 0x800A8D18)}
    assert list(literals.values()) == [0x43FB8000, 0x44484000]
    print(proof.prove(compiled, retail, literals, literals))
    return compiled, retail


def replay(compiled, retail):
    for i in range(256):
        c = guest.Case(seed=i % 8, mode=i, phase=8*(i % 2), style=(0, 1, 2, 15)[i % 4],
                       heading=63*i, x=-3.75, y=-2.25-i, z=0.75+i)
        packet, calls = guest.reference(c)
        for words in (retail, compiled):
            result = guest.Machine(words, c).run()
            assert result.payloads[0][0] == packet and result.calls == calls
            assert result.r[2] == result.submits == 1
    cases = 0
    for entry, style, mode, count, step in itertools.product(
            callers.PARENTS, (0, 1, 2, 15), (0, 255), range(4), (7, -128)):
        c = guest.Case(seed=count, mode=mode, style=style, phase=8*(count % 2))
        a, b = [callers.Connected(w, c, None, entry, count, step).run()
                for w in (retail, compiled)]
        assert a.forwarded == b.forwarded and a.payloads == b.payloads
        assert a.submits == b.submits == len(a.forwarded)
        cases += 1
    print(f"Verified 256 direct cases and {cases} cases through four retail callers")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        replay(*verify(Path(folder)))
