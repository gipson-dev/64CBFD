"""Check the spatial leaf collector against US code and its visibility caller."""
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_relative_spatial_query_oracle as oracle

OBJ = "build/src/game/generated_13BB20.c.o"


class DirectQuery(oracle.Oracle):
    def __init__(self, *args, **kwargs):
        # All three streams now use retail's register roles at each observation.
        kwargs["raw"] = False
        super().__init__(*args, **kwargs)


def controls(body, native):
    assert native
    changes = {
        "inclusive_x": ("absX < limit", "absX <= limit"),
        "inclusive_z": ("(u32)z)) < limit", "(u32)z)) <= limit"),
        "signed_extent": ("u16 extent", "s16 extent"),
        "ignore_radius": ("(u32)radius +", "0u +"),
        "skip_child": ("offset = child;", "offset = node->nextOffset;"),
        "wrong_count": ("return count;", "return count + 1;"),
    }
    assert all(body.count(old) == 1 for old, _ in changes.values())
    return {key: body.replace(old, new) for key, (old, new) in changes.items()}


def verify(tmp):
    check_compiler({OBJ: [(oracle.F, 224, 2)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "query.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    source = (GAME / args[-1]).read_text()
    start = source.index("#define SPATIAL_ABS_13BB20")
    end = source.index("\n}", source.index("s32 func_1510F720(", start)) + 2
    header = "#include <ultra64.h>\nextern u8 *D_800DBE48;\n"
    (tmp / "selected-semantic-input.c").write_text(header + source[start:end] + "\n")
    retail = list(struct.unpack_from(">56I", (GAME / "conker.us.bin").read_bytes(), oracle.ROM))

    def images(label="guest", entry=oracle.ENTRY, s=oracle.SYMS):
        compiled = oracle.linked(raw, label + "-raw", entry, s)
        padded = oracle.linked(GAME / OBJ, label + "-padded", entry, s)
        expected = retail.copy()
        address = s["D_800DBE48"]
        expected[7] = (expected[7] & 0xFFFF0000) | ((address + 0x8000) >> 16)
        expected[8] = (expected[8] & 0xFFFF0000) | (address & 0xFFFF)
        if entry == oracle.ENTRY:
            assert expected == retail
        assert expected == compiled == padded
        return [expected, compiled, padded]

    with patch.multiple(oracle, r=GAME.parent, o=tmp, images=images, Oracle=DirectQuery,
                        controls=controls):
        images("initial")
        print(oracle.native_suite(), flush=True)
        print(oracle.caller_suite(), flush=True)
        print(oracle.guest_suite(), flush=True)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
