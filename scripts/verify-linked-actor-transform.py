"""Recompile the linked actor transform and exercise the retail caller window."""
from pathlib import Path
import runpy
import tempfile

screen = runpy.run_path(str(Path(__file__).with_name("screen-ido-passes.py")))
from tools.tests import game_linked_actor_transform_15102d90_oracle as guest
from tools.tests import game_linked_actor_transform_15102d90_window as caller


def main():
    if not __debug__:
        raise RuntimeError("Assertions required")
    game = screen["GAME"]
    name = "func_15102D90"
    _, command, rows = next(screen["jobs"]([name]))
    assert "-Wab,-noxbb" in command and command[-2].endswith(".branch.compact")
    assert len(rows) == 17 and not screen["has_length_edits"](rows)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "independent-selected.o"
        screen["run"](["../ido/ido5.3_recomp/cc", *command[:-3], "-o", obj, command[-1]], game)
        raw = screen["body"](obj, name)
        fitted = screen["body"](game / "build/src/game/generated_12FDD0.c.o", name)
        assert len(raw) == len(fitted) == 74
        assert raw[0][0] == 0x27BDFFB0
        assert [i for i, (_, refs) in enumerate(raw) if refs] == [40, 52, 63]
        assert [refs for _, refs in raw] == [refs for _, refs in fitted]
        assert screen["edited_body"](raw, rows, name) == fitted
        assert [i for i, pair in enumerate(zip(raw, fitted)) if pair[0] != pair[1]] == [
            18, *range(22, 32), 33, *range(35, 40)]
        slot = slice(0x130240, 0x130368)
        linked = (game / "build/conker.us.bin").read_bytes()[slot]
        assert len(linked) == 296 and linked == (game / "conker.us.bin").read_bytes()[slot]
        # The historical oracle writes reports beside the trial object.
        previous = guest.out
        try:
            guest.out = Path(tmp)
            assert guest.main()["cases"] == 2048
            assert caller.main()["cases"] == 4096
        finally:
            guest.out = previous


if __name__ == "__main__":
    main()
