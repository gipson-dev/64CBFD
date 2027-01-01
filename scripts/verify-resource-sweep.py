"""Verify the resource sweep's raw register changes and linked US slot."""
from pathlib import Path
import runpy
import tempfile

screen = runpy.run_path(str(Path(__file__).with_name("screen-ido-passes.py")))
game = screen["GAME"]
name = "func_15114A1C"


def retail_word(index, word):
    # The prologue and epilogue save the same register set in both objects.
    if index < 11 or index > 81:
        return word
    if index in (44, 61):
        assert word == 0
        return 0x00A02025  # move a0, a1 in the release call delay slot
    opcode = word >> 26
    if opcode in (2, 3):
        return word
    # Count and resource, index and slot offset, record stride, table and type.
    roles = {5: 4, 4: 5, 17: 16, 16: 17, 19: 20, 20: 22, 22: 23}
    result = word
    for shift in ((21, 16, 11) if opcode == 0 else (21, 16)):
        reg = (word >> shift) & 31
        result ^= (reg ^ roles.get(reg, reg)) << shift
    return result


def main():
    if not __debug__:
        raise RuntimeError("Assertions required")
    _, command, rows = next(screen["jobs"]([name]))
    assert "-Wo,-no_r23" in command and command[-2].endswith(".branch.compact")
    assert len(rows) == 34 and not screen["has_length_edits"](rows)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "raw.o"
        screen["run"](["../ido/ido5.3_recomp/cc", *command[:-3], "-o", obj, command[-1]], game)
        raw = screen["body"](obj, name)
    assert len(raw) == 94 and sum(len(refs) for _, refs in raw) == 18
    target = screen["edited_body"](raw, rows, name)
    assert target == screen["body"](game / "build/src/game/generated_13D350.c.o", name)
    for i, (word, refs) in enumerate(raw):
        assert (retail_word(i, word), refs) == target[i], i
    assert sum(x != y for x, y in zip(raw, target)) == len(rows)
    slot = slice(0x141ECC, 0x142044)
    linked = (game / "build/conker.us.bin").read_bytes()[slot]
    assert len(linked) == 376 and linked == (game / "conker.us.bin").read_bytes()[slot]
    print("Resource sweep verified across 94 words, 18 bindings and 34 guarded sites")


if __name__ == "__main__":
    main()
