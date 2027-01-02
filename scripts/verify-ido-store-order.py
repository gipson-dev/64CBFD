#!/usr/bin/env python3
"""Locate IDO ordering differences for the scale matrix and HUD sprite routines."""
import csv
import os
from pathlib import Path
import runpy
import shlex
import subprocess
import tempfile

screen = runpy.run_path(str(Path(__file__).with_name("screen-ido-passes.py")))
GAME = screen["GAME"]
STAGES = ("uopt", "ugen", "as1")


def capture(folder, command, name, text):
    # Reuse the same source path so the file name cannot change debug records.
    source = folder / "trial.c"
    source.write_text(text)
    obj = folder / "trial.o"
    subprocess.run([folder / "cc", *command[1:-2], obj, source], cwd=GAME,
                   env=dict(os.environ, CAP=str(folder)), check=True)
    inputs = {}
    for stage in STAGES:
        args = (folder / (stage + ".args")).read_text().splitlines()
        index = args.index("-O2") + 1 if stage == "uopt" else args.index("-o") - 1
        if not args[index].startswith("/tmp/"):
            raise ValueError((stage, args))
        inputs[stage] = (folder / (stage + "-" + Path(args[index]).name)).read_bytes()
        if not inputs[stage]:
            raise ValueError(f"Empty {stage} input")
    return inputs, screen["body"](obj, name)


def stores(data):
    # IDO 5.3 big-endian binary assembler records for sw zero,56(a0)
    # and swc1 f4,60(a0). Reject missing, duplicated or unaligned records.
    records = {bytes.fromhex("00000000001700ae0010000000000038"): 56,
               bytes.fromhex("00000000001700f2481000000000003c"): 60}
    if len(data) % 16:
        raise ValueError("Truncated binasm")
    order = [records[data[i:i+16]] for i in range(0, len(data), 16)
             if data[i:i+16] in records]
    if sorted(order) != [56, 60]:
        raise ValueError(order)
    return order


def variants(source, matrix):
    yield "control", source
    if matrix:
        zero = "    matrix[3][2] = 0;"
        one = "    *(f32 *)&matrix[3][3] = 1.0f;"
        yield "swap", source.replace(zero + "\n" + one, one + "\n" + zero)
    else:
        for axes in ("X", "Y", "XY"):
            text = source
            for axis in axes:
                line, = [s for s in source.splitlines() if f"packet.extent{axis} = size *" in s]
                text = text.replace(line, line.replace("size * ", "")[:-1] + " * size;")
            yield axes, text


def check(folder, plan, source, name, offsets):
    command, = [shlex.split(line) for line in plan.splitlines()
                if line.endswith(" " + source) and "/cc -c " in line]
    assert command[-3] == "-o"
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    assert sorted(int(row["offset"], 0) for row in rows) == [4*i for i in offsets]
    matrix = name == "func_150A7CB0"
    seen = set()
    for label, text in variants((GAME / source).read_text(), matrix):
        assert text not in seen
        seen.add(text)
        inputs, code = capture(folder, command, name, text)
        if label == "control":
            original, raw = inputs, code
            target = screen["edited_body"](raw, rows, name)
            assert len(raw) == len(target) == (19 if matrix else 195)
            assert [i for i in range(len(raw)) if raw[i] != target[i]] == offsets
            obj = folder / "original.o"
            subprocess.run([*command[:-2], obj, source], cwd=GAME, check=True)
            assert raw == screen["body"](obj, name)
        expected = list(raw)
        if not matrix:
            for axis, index in (("X", 89), ("Y", 98)):
                if axis in label:
                    word, bindings = raw[index]
                    assert word & 0xffe0003f == 0x46000002
                    swap = ((word >> 11 ^ word >> 16) & 31) * 0x10800
                    expected[index] = (word ^ swap, bindings)
        assert list(code) == expected, (name, label)
        changed = [stage for stage in STAGES if inputs[stage] != original[stage]]
        if matrix:
            assert stores(inputs["as1"]) == ([56, 60] if label == "control" else [60, 56])
            assert [code[i][0] for i in (16, 17, 18)] == [0xAC800038, 0x03E00008, 0xE484003C]
        else:
            assert changed == ([] if label == "control" else list(STAGES)), label
        print(name, label, "changed inputs", changed, "raw differences", [i for i, word in enumerate(code) if word != target[i]])

    if not matrix:
        # Stage both scale factors before the packet stores. This fixes the
        # multiply operands but expands the frame and moves the packet.
        text = (GAME / source).read_text()
        text = text.replace("s16 first;", "s32 first;")
        text = text.replace("f32 wave, size, scaleX;", "f32 wave, size, scaleX, scaleY;")
        text = text.replace("wave = -0.2f * wave", "scaleY = -0.2f * wave")
        text = text.replace("packet.extentY = size * wave;", "packet.extentY = size * scaleY;")
        _, trial = capture(folder, command, name, text)
        assert len(trial) == len(target)
        differences = [i for i in range(len(target)) if trial[i] != target[i]]
        assert differences == [0, 16, 17, 51, 99, 106, 125, 127, 141, 194], differences
        for i in differences:
            word, bindings = target[i]
            assert trial[i] == (word + (-8 if i == 0 else 8), bindings)
        print(name, "staged scales match both multiplies, frame grows by 8 bytes")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    plan = subprocess.run(["make", "-Bn", "build/src/game_D5160.c.o", "build/src/game_BC510.c.o"],
                          cwd=GAME, capture_output=True, text=True, check=True).stdout
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        folder = Path(tmp)
        screen["setup"](folder)
        check(folder, plan, "src/game_D5160.c", "func_150A7CB0", [16, 18])
        check(folder, plan, "src/game/translation_units/hud_sprites.c", "func_15090630", [])
