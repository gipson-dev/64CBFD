"""Verify the floor-impact callback's raw return paths and eight setup guards."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

from unicorn import Uc

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_floor_impact_match import FloorImpactTests, ENTRY
from tools.tests.test_game_projected_packet_draw import native_command

NAME = "func_1518AD20"
UNIT = "src/game/generated_1B81D0.c"
TARGET = "build/" + UNIT + ".o"


def guest(retail, raw):
    # The historical test synthesizes its second image from the old guards.
    # Feed the freshly compiled and relocated body to that same oracle instead.
    write = Uc.mem_write
    images = iter([retail, raw])

    def install(cpu, address, data):
        if address == ENTRY:
            data = next(images)
        return write(cpu, address, data)

    with patch.object(Uc, "mem_write", install):
        FloorImpactTests("test_fragments").test_fragments()
    assert next(images, None) is None


HARNESS = r"""
f32 D_800A73D0 = .4f, D_800A73D4 = -1.3f, D_800A73D8 = .05f, D_800A73DC = 511;
static FragmentSource src;
static Func1518B1D8Object child;
static int calls, spawns, submitted, colors, bad, wanted;

s32 func_150ADA20(void) { calls++; return wanted - 4; }
f32 func_150ADA68(void) { calls++; return .5f; }
f32 func_151423D8(u8 angle) { calls++; return .25f; }

void *func_15132A4C(void *packet, s32 a, s32 b, s32 c, u8 slot, s32 context) {
    BurstDescriptor124 *p = packet;
    bad |= p->resource != src.resource || p->duration != 50 || p->flags != 0x9E8 ||
           p->scale.x != 1 || p->scale.y != 1 || p->scale.z != 1 ||
           p->position.y != src.floor || slot != src.slot || context != src.context;
    return ++spawns & 1 ? &child : NULL;
}

void func_151429E0(u8 palette, u8 *r, u8 *g, u8 *b) {
    colors++;
    bad |= palette != (src.resource == 4);
    *r = *g = *b = palette;
}

u8 *func_1518CA80(EffectDescriptor1518CA80 *p, u8 mode) {
    submitted++;
    bad |= mode != 1 || p->position.y != src.floor || p->alpha != 255 ||
           p->firstRGB[0] != (src.resource == 4) || p->secondRGB[2] != p->firstRGB[0];
    return NULL;
}

static int run(void) {
    f32 heights[] = {9, 10, 11, __builtin_nanf("")};
    src.floor = 10;
    src.context = 12;
    src.slot = 7;
    for (int i = 0; i < 4; i++)
    for (int size = 1; size <= 4; size++)
    for (int id = 4; id <= 6; id++)
    for (wanted = 4; wanted <= 7; wanted++) {
        calls = spawns = submitted = colors = 0;
        child.unk170 = 0;
        src.position.y = heights[i];
        src.size = size * .25f;
        src.resource = id;
        if (func_1518AD20(&src) != (i != 0) || bad) return 1;
        if (i && (calls || spawns || submitted || colors)) return 2;
        if (!i && (spawns != wanted || child.unk170 != 10 ||
                   submitted != 1 || colors != 2)) return 3;
    }
    return 0;
}

__attribute__((force_align_arg_pointer)) void _start(void) {
    int status = run();
    __asm__ volatile("int $0x80" : : "a"(1), "b"(status) : "memory");
}
"""


def verify(tmp):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = tmp / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / TARGET, NAME)
    assert len(raw) == len(fitted) == 1164
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    changed = [i for i in range(0, 1164, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert changed == [int(row["offset"], 0) for row in rows] == [96, 100, 104, 128, 132, 136, 140, 144]
    for i, row in zip(changed, rows):
        for key, code, rel in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert struct.unpack_from(">I", code, i)[0] == int(row[key], 0)
            assert row[key + "_relocations"] == ("|".join(":".join(x) for x in rel.get(i, ())) or "-")
        assert row["omit"] == "false" and not row["insert_after"]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == ENTRY
    pos = elf_slot_offset(elf, ENTRY, 1164)
    retail = elf[pos:pos+1164]
    assert struct.pack(">291I", *bound_blob(fitted, bindings, symbols)) == retail
    guest(retail, struct.pack(">291I", *bound_blob(raw, refs, symbols)))
    source = (GAME / UNIT).read_text()
    unit = tmp / "floor.c"
    unit.write_text(source[:source.index("\n}", source.index("s32 " + NAME + "(")) + 2] + HARNESS)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "floor"
        subprocess.run(native_command(opt) + [unit, "-o", exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
    print("291 words, 8 guards, 288 guest runs, 576 native runs")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as path:
        verify(Path(path))
