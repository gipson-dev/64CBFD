"""Screen attachment RNG stack offsets under IDO without changing production."""
import itertools
import shlex
import struct
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.pad_generated_object import parse_object

NAME = "func_151C5280"
OBJ = "build/src/game/generated_1F2730.c.o"
SAMPLES = (113, 115, 138, 147)


def candidates(body):
    """Keep RNG calls sequenced. Vary scalar homes and selection forms."""
    yield "control", body
    begin = body.index("    union {")
    end = body.index("    struct126 *descriptor;")
    head = body[:begin] + "    struct17 up;\n" + body[end:body.index("    /* The up")]
    head = head.replace("&scratch.up", "&up")
    arrays = "    struct17 *input[2], *output[2];"
    head = head.replace("    " + arrays, "")
    call = body[body.index("    func_151C229C"):body.index("#else")] + body[body.index("#endif")+6:]
    call = call.replace("scratch.samples.width", "width").replace("func_150ADA68()", "length")
    call = call.replace("func_150ADA20()", "roll")
    choices = [("opacity", "actor->unk1D4 != NULL", 255, 128), ("tone", "D_800BE616", -1, 2)]
    for name, condition, yes, no in choices:
        call = call.replace(f"{condition} ? {yes} : {no}", name)
    draws = "    width = func_150ADA68();\n    length = func_150ADA68();\n    roll = func_150ADA20();\n"
    for opacity, tone, mask in itertools.product(("u8", "s32"), ("s8", "s32"), range(4)):
        types = {"opacity": opacity, "tone": tone, "roll": "u32", "length": "f32", "width": "f32"}
        selects = ""
        for i, (name, condition, yes, no) in enumerate(choices):
            if mask & (1 << i):
                selects += f"    if ({condition}) {name} = {yes}; else {name} = {no};\n"
            else:
                selects += f"    {name} = {condition} ? {yes} : {no};\n"
        for order in itertools.permutations(types):
            decl = arrays + "\n" + "".join(f"    {types[x]} {x};\n" for x in order)
            prefix = head.replace("    if (actor == NULL)", decl + "    if (actor == NULL)")
            label = f"{opacity}-{tone}-{mask}-" + "-".join(order)
            yield label, prefix + draws + selects + call


def score(raw, fitted):
    code, refs = raw
    target, sites = fitted
    if len(code) != len(target) or refs != sites:
        return "layout or relocation"
    words = struct.unpack(">194I", code)
    expected = struct.unpack(">194I", target)
    diff = {i for i, pair in enumerate(zip(words, expected)) if pair[0] != pair[1]}
    if not diff:
        return "direct"
    if diff.difference(SAMPLES) or any((words[i] ^ expected[i]) >> 16 for i in diff):
        return "other changes"
    return f"{len(diff)} differences at sample offsets " + ",".join(hex(words[i] & 65535) for i in SAMPLES)


def screen(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and " -o " + OBJ + ".compact " in line]
    source = (GAME / cmd[-1]).read_text()
    start = source.index("void " + NAME + "(")
    end = source.index("\n}", start) + 2
    fitted = payload(GAME / OBJ, NAME)
    if len(fitted[0]) != 776 or len(fitted[1]) != 20:
        raise ValueError("Unexpected attachment slot")
    path, obj = tmp / "variants.c", tmp / "variants.o"
    cases = candidates(source[start:end])
    counts = Counter()
    while group := list(itertools.islice(cases, 64)):
        text = "\n".join(body.replace(NAME, f"{NAME}_{i}") for i, (_, body) in enumerate(group))
        path.write_text(source[:start] + text + source[end:])
        subprocess.run([*cmd[:-2], obj, path], cwd=GAME, check=True)
        data, symbols, refs = parse_object(obj)
        for i, (label, _) in enumerate(group):
            symbol = symbols[f"{NAME}_{i}"]
            lo = symbol["value"]
            hi = lo + symbol["size"]
            raw = data[lo:hi], {at-lo: rows for at, rows in refs.items() if lo <= at < hi}
            result = score(raw, fitted)
            if label == "control":
                print("control", result, flush=True)
                if result != "2 differences at sample offsets 0xb0,0x8c,0xb0,0x8c":
                    raise ValueError("Batch control no longer reproduces production")
                continue
            counts[result] += 1
            if result == "direct":
                print("Review independently:", label, flush=True)
    print("variants", sum(counts.values()))
    for result, count in sorted(counts.items()):
        print(count, result)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        screen(Path(folder))
