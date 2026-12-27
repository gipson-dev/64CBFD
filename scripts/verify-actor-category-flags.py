"""Recompile the actor category gates and replay them against the US image."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_category_flags_15039cc8_programs import SYMBOLS, bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_actor_category_flags_15039cc8_reference as ref

NAME = "func_15039CC8"
OBJ = "build/src/game/generated_64120.c.o"


def compile_actor(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if f" -o {OBJ}.compact " in line]
    path = tmp / "actor.o"
    subprocess.run([*command[:-2], path, command[-1]], cwd=GAME, check=True)
    code, refs = payload(path, NAME)
    padded, fitted_refs = payload(GAME / OBJ, NAME)
    assert len(code) == len(padded) == 520 and refs == fitted_refs and len(refs) == 8
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert not rows and code == padded
    return [list(bound_blob(data, refs, SYMBOLS)) for data in (code, padded)]


def replay(tmp):
    image = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def retail(address, length):
        offset = address - 0x15000000 + 0x2D4B0 if address < 0x80000000 else address - 0x80000000 + 0x1A4AC0
        data = image[offset:offset + length]
        start = elf_slot_offset(elf, address, length)
        assert len(data) == length and data == elf[start:start + length]
        return data

    raw, padded = compile_actor(tmp)
    original = list(struct.unpack(">130I", retail(ref.ENTRY, 520)))
    assert original == padded == raw
    # Supply the existing oracle with current retail fixtures in a disposable directory.
    (tmp / "original-caller.bin").write_bytes(retail(ref.CALLER, 44))
    rows = []
    for i, count in enumerate(retail(ref.COUNTS, 24)):
        pointer, = struct.unpack(">I", retail(ref.POINTERS + 4 * i, 4))
        values = struct.unpack(f">{count}H", retail(pointer, count * 2)) if count else ()
        rows.append(dict(mode=i + 1, count=count, values=values))
    (tmp / "data-audit.json").write_text(json.dumps(dict(list_rows=rows)))
    ref.O = tmp
    cases = ref.corpus()
    coverage, caller = set(), set()
    for case in cases:
        expected = ref.reference(ref.fixture(case), case)
        baseline = ref.Oracle(original, case).run()
        assert (ref.public(baseline.memory), baseline.calls, baseline.r[2],
                baseline.fcsr, baseline.fp_events) == expected[:5]
        if not case.caller:
            assert baseline.trace == expected[5]
        for words in (raw, padded):
            actual = ref.Oracle(words, case).run()
            for field in ("memory", "trace", "r", "f", "calls", "fcsr", "fp_events"):
                assert getattr(actual, field) == getattr(baseline, field), (case, field)
        for pc in baseline.visits:
            if ref.ENTRY <= pc < ref.ENTRY + 520:
                coverage.add((pc - ref.ENTRY) // 4)
            if ref.CALLER <= pc < ref.CALLER + 44:
                caller.add((pc - ref.CALLER) // 4)
    assert set(range(130)) - coverage == {66, 73, 80, 122}
    assert caller == set(range(11)) and len(cases) == 2408
    print(f"{len(cases)} cases including {sum(c.caller for c in cases)} caller cases passed")


def native(tmp):
    from tools.tests.test_game_projected_packet_draw import native_command
    from tools.tests.test_game_row_destination_fill import START

    source = (GAME / "src/game/generated_64120.c").read_text()
    start = source.index("void func_15039CC8(struct struct127 *actor) {")
    body = source[start:source.index("\n}", start)+2]
    code = """
#include <ultra64.h>
#include "functions.h"
u8 D_800BE9B4, D_80097E7C[256], D_80098050[256];
u16 *D_80084380[256];
static struct127 actor;
static u8 descriptor[64];
static u16 ids[] = { 1, 0x15 };
""" + body + """
int run(void) {
    D_80084380[0] = ids;
    D_80098050[0] = 2;
    actor.health = 1;
    for (int i = 0; i < 64; i++) {
        for (int k = 0; k < 64; k++) descriptor[k] = 0xAA;
        actor.id = (i & 1) ? 0x53 : 3;
        actor.unk84.uh = (i & 2) ? 0x15 : 2;
        actor.channel_descriptor = (i & 4) ? descriptor : NULL;
        actor.unk2FB = 0x81;
        D_800BE9B4 = i & 8;
        D_80097E7C[actor.id] = !!(i & 16);
        actor.health = !(i & 32);
        func_15039CC8(&actor);
        int hit = (i & 4) && (i & 16) && (i & (2 | 32));
        if (actor.unk2FB != (hit ? 0x85 : 0x81)) return 1;
        for (int k = 0; k < 64; k++) {
            int expected = 0xAA;
            if ((i & 4) && ((i & 8) || (i & 3) == 3) && k >= 48 && k < 57)
                expected = k < 51 ? 40 : k < 54 ? 0 : 4;
            if (descriptor[k] != expected) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = tmp / "actor.c", tmp / "actor"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [("index < 3", "index < 2"), ("= 40;", "= 39;"), ("|= 4;", "|= 8;")]:
        assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("64 native cases per profile and three negative controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
        replay(Path(folder))
