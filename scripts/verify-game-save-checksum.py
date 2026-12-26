"""Verify the live save checksum routine and its submission call."""
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_save_checksum_submit_match import HEADERS
from tools.tests import game_save_checksum_submit_oracle as oracle

SOURCE = "src/game_33990.c"


def caller_cases(window, words):
    class Caller(oracle.Oracle):
        def record_call(self, target):
            if target == oracle.ENTRY:
                self.calls.append((target, ()))
            else:
                super().record_call(target)

    connected = {oracle.ENTRY + 4*i: word for i, word in enumerate(words)}
    for count, case in enumerate(itertools.islice(oracle.cases(), 0, None, 47), 1):
        initial = oracle.fixture(case)
        machine = Caller(window, initial, case, entry=0x1501C6C4, connected=connected)
        machine.window_end = 0x1501C6EC
        machine.code = oracle.WindowCode(dict(machine.code), machine)
        try:
            machine.run()
        except oracle.WindowBoundary:
            pass
        else:
            raise AssertionError("Caller did not reach the next dispatch")
        want, calls, observations = oracle.reference(oracle.fixture(case), case)
        assert oracle.public(machine.memory) == oracle.public(want)
        assert machine.calls == [(oracle.ENTRY, ()), *calls]
        assert machine.observations == observations
    print("Caller cases", count)


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "selected-final.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert oracle.F not in (GAME / "retail_word_patches.us.csv").read_text()
    fitted = tmp / "qualified-padded.o"
    fitted.write_bytes((GAME / obj).read_bytes())
    asm = tmp / "original.s"
    asm.write_text('.include "macro.inc"\n.set noreorder\n.set noat\n.text\n' +
                   (GAME / "asm/nonmatchings/game_33990/func_15007360.s").read_text() +
                   "\n.size func_15007360, .-func_15007360\n")
    original = tmp / ("original-" + oracle.F + ".o")
    subprocess.run(["mips-linux-gnu-as", "-EB", "-march=vr4300", "-I", "include",
                    "-o", original, asm], cwd=GAME, check=True)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def retail(address, size):
        off = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[off:off+size]
        return rom[off:off+size]

    words = list(struct.unpack(">56I", retail(oracle.ENTRY, 224)))
    for i, path in enumerate((original, raw, fitted)):
        assert oracle.linked(path, "body" + str(i)) == words
    assert payload(raw, oracle.F) == payload(fitted, oracle.F)
    source = (GAME / SOURCE).read_text()
    start = source.index("void func_15007360(void) {")
    body = source[start:source.index("\n}", start) + 2]
    headers = HEADERS
    (tmp / "selected-semantic-input.c").write_text(headers + "/* Recompute checksum. */\n" + body)
    caller_cases(list(struct.unpack(">4I", retail(0x1501C6C4, 16))), words)
    print(oracle.guest_suite())
    print(oracle.native_suite())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory, patch.object(oracle, "o", Path(directory)):
        verify(Path(directory))
