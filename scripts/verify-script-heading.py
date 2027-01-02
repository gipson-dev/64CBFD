"""Verify the script heading selector, jump table and helper side effects."""
from pathlib import Path
import runpy
import struct
import tempfile

screen = runpy.run_path(str(Path(__file__).with_name("screen-ido-passes.py")))
from tools.tests import game_heading_selector_1507aa48_oracle as guest


def main():
    if not __debug__:
        raise RuntimeError("Assertions required")
    game = screen["GAME"]
    name = "func_1507AA48"
    _, command, rows = next(screen["jobs"]([name]))
    assert "-Wab,-no_at_compression" in command and command[-2].endswith(".paired.compact")
    assert len(rows) == 21 and not screen["has_length_edits"](rows)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "heading.o"
        screen["run"](["../ido/ido5.3_recomp/cc", *command[:-3], "-o", obj, command[-1]], game)
        raw = screen["body"](obj, name)
        fitted = game / "build/src/game_A28B0.c.o"
        assert len(raw) == 154 and raw[0][0] == 0x27BDFFE8
        start = screen["parse_object"](obj)[1][name]["value"]
        pool = screen["sections"](obj)[".rodata"][1]
        offsets = [address - start for address in struct.unpack_from(">9I", pool)]
        assert offsets == guest.qualify.DERIVATION["normalized_table_offsets"]
        projected = screen["edited_body"](raw, rows, name)
        assert sum(x != y for x, y in zip(raw, projected)) == len(rows)
        # The padder names the local switch pool when fitting the object.
        named = [(word, tuple((kind, guest.qualify.RODATA if sym == ".rodata" else sym)
                              for kind, sym in refs)) for word, refs in projected]
        assert named == screen["body"](fitted, name)
        slot = slice(0xA7EF8, 0xA8160)
        retail = (game / "conker.us.bin").read_bytes()[slot]
        assert retail == (game / "build/conker.us.bin").read_bytes()[slot]
        assert struct.pack(">154I", *guest.words(fitted)) == retail
        cases = guest.cases()
        assert set(range(256)) <= {case.command for case in cases}
        for words in (guest.words(obj), struct.unpack(">154I", retail)):
            for case in cases:
                machine = guest.Oracle(words, guest.fixture(case, offsets=offsets), case)
                machine.run()
                guest.check(machine, case)
        print(f"Verified 154 words, nine switch offsets and {len(cases)} cases per stream")


if __name__ == "__main__":
    main()
