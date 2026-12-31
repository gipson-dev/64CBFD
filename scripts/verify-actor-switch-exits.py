"""Verify actor switch exits and their retained GameData jump tables."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_1C1150.c"
TARGET = "build/" + UNIT + ".o"
SLOTS = [
    ("func_15194BF0", 100, 0x1C20A0, [(52, "jtbl_800A82F0_game"), (112, "jtbl_800A8464_game")]),
    ("func_15194FF4", 123, 0x1C24A4, [(72, "jtbl_800A84C0_game"), (104, "jtbl_800A86A8_game")]),
]


def verify(tmp):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = tmp / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] in {s[0] for s in SLOTS}]
    for name, words, offset, tables in SLOTS:
        raw, refs = payload(obj, name)
        fitted, bindings = payload(GAME / TARGET, name)
        assert len(raw) == len(fitted) == words * 4
        changes = [i for i in range(0, len(raw), 4)
                   if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
        expected = [i + delta for i, _ in tables for delta in (0, 8)]
        assert changes == sorted(int(r["offset"], 0) for r in rows if r["function"] == name) == expected
        for i, table in tables:
            for pos, kind in [(i, "R_MIPS_HI16"), (i+8, "R_MIPS_LO16")]:
                assert refs[pos] == [(kind, ".rodata")]
                assert bindings[pos] == [(kind, table)]
                assert raw[pos:pos+2] == fitted[pos:pos+2]
        address = int(name[5:], 16)
        assert symbols[name] == address
        pos = elf_slot_offset(elf, address, len(raw))
        code = struct.pack(f">{words}I", *bound_blob(fitted, bindings, symbols))
        with (GAME / "conker.us.bin").open("rb") as image:
            image.seek(offset)
            assert code == elf[pos:pos+len(raw)] == image.read(len(raw))
        print(name, words, "words, four table bindings")


def native(tmp):
    unit = (GAME / UNIT).read_text()
    source = tmp / "exits.c"
    parts = []
    for name, *_ in SLOTS:
        start = unit.index("void " + name + "(", unit.index("/* Dispatch the actor reaction"))
        parts.append(unit[start:unit.index("\n}", start)+2])
    typedef = unit[unit.rindex("typedef struct {", 0, unit.index("} PresetPayload1C1150;")):
                   unit.index("} PresetPayload1C1150;") + len("} PresetPayload1C1150;")]
    source.write_text(HARNESS + typedef + "\n" + "\n".join(parts) + CASES)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "test"
        subprocess.run(native_command(opt) + [source, "-o", exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, "actor exits passed")


HARNESS = r"""
#include <ultra64.h>
#include "structs.h"
struct127 D_800CC2D0[2], actor, source;
u8 D_800BE616, created[256];
int calls, success, preset;
s32 func_15136C3C(void *a, int b, int c, int d, int e, int f, int g, int h) {
    calls = calls * 10 + 1;
    return 0;
}
void func_15145A50(struct127 *a) { calls = calls * 10 + 2; }
void func_1507CD64(struct127 *a, s32 b) { __builtin_trap(); }
void func_15063B64(struct127 *a) { __builtin_trap(); }
void func_15190518(u8 *a) { calls = calls * 10 + 3; }
void *func_1518F51C(void *a, u8 b, s16 value, s8 d, s8 e, s8 f, u8 g, s32 h, u8 i, s32 j) {
    calls = calls * 10 + 4;
    preset = value;
    return success ? created : NULL;
}
void *memcpy(void *out, const void *in, u32 size) {
    for (u32 i = 0; i < size; i++) ((u8 *)out)[i] = ((const u8 *)in)[i];
    return out;
}
"""

CASES = r"""
static int run(void) {
    for (int i = 0; i < 6; i++) {
        actor.id = i < 3 ? 22 : 124;
        actor.unk65 = i % 3;
        calls = 0;
        for (int j = 0; j < 2; j++) {
            D_800CC2D0[j].unk232 = 9;
            D_800CC2D0[j].unk218 = (void *)&actor;
        }
        func_15194BF0(NULL, &actor, NULL);
        if (calls != (i < 3 ? 12 : 0) || actor.unk65) return 1;
        for (int j = 0; j < 2; j++) {
            int hit = j + 1 == i % 3;
            if (D_800CC2D0[j].unk232 != (hit ? 10 : 9) ||
                D_800CC2D0[j].unk218 != (hit ? NULL : (void *)&actor)) return 2;
        }
    }
    for (int i = 0; i < 64; i++) {
        u8 *flag = (u8 *)&D_800CC2D0[0] + 0x1AC;
        *flag = 0;
        actor.id = i & 32 ? 180 : 0;
        actor.unk31C = i & 1 ? (void *)&D_800CC2D0[0] : NULL;
        success = i & 2;
        D_800BE616 = i & 4;
        source.id = 255;
        source.unk124 = i & 8 ? 2 : 0;
        calls = preset = 0;
        created[0x90] = 0;
        func_15194FF4(&source, &actor, i & 16);
        int copied = success && D_800BE616 && (i & 16);
        if (calls != 34 || preset != (D_800BE616 ? 250 : 300)) return 3;
        if (*flag != (copied && (i & 1)) || created[0x90] != (copied ? 125 : 0)) return 4;
        if (copied) {
            PresetPayload1C1150 payload;
            memcpy(&payload, created + 0x90, sizeof(payload));
            if (payload.count != 5 || payload.source != (i & 8 ? &D_800CC2D0[1] : &source)) return 5;
        }
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    int status = run();
    __asm__ volatile("int $0x80" : : "a"(1), "b"(status) : "memory");
}
"""

if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
        native(Path(folder))
