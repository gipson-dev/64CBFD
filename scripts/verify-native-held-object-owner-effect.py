"""Compile the named C routines with 32-bit pointers and modeled external helpers."""
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

sources = {
    "func_15073A50": "src/game_981E0.c",
    "func_1519E464": "src/game/generated_1CA420.c"
}
h = """
#include "cbfd_function_names.h"
#include <ultra64.h>
#include "structs.h"
#define check(x) do { if (!(x)) return 1; } while (0)
static struct127 actor, nextActor, *D_800D154C, D_800CC2D0[26];
static s32 D_800D1580;
static u8 D_800C3E78=7;
static f32 D_8009A0D8=-15;
static int calls, bad, scenario;
static s32 func_1505D024(struct127 *item, s32 command, u16 mode, s32 player) {
    calls++;
    if(item!=&D_800CC2D0[3] || command!=(D_800D1580 & 0xFF00FF) || mode || player!=7 ||
       item->immune || actor.unk13C) bad=1;
    D_800D1580=0;
    D_800D154C=&nextActor;
    return 0;
}
struct GameListNode;
static u8 *func_1519D030(u8 *, s32, s16, u8, u8, s32);
static s32 func_1514ED3C(struct GameListNode *, s32, void *);
static void func_1514EC1C(s32, s32, s32);
"""
for key, path in sources.items():
    source = (ROOT / "conker" / path).read_text()
    if key == "func_1519E464":
        for name in ("OwnerEffectPayload1519E464", "OwnerEffectRecord1519E464"):
            end = source.index("} " + name + ";") + len(name) + 3
            h += source[source.rindex("typedef struct", 0, end):end] + "\n"
    h += re.search(r"^[\w *]+?\b" + key + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[0] + "\n"

h += """
static OwnerEffectRecord1519E464 record;
static u8 effect;
static u8 *func_1519D030(u8 *owner, s32 preset, s16 duration, u8 persistent, u8 slot, s32 ctx) {
    calls=calls*10+1;
    if(owner!=(u8 *)&actor || preset!=3 || duration!=-6 || persistent!=(scenario&1) ||
       slot!=222 || ctx!=198) bad=1;
    record.payload.owner=(u8 *)&nextActor;
    return scenario>=4 ? &effect : NULL;
}
static s32 func_1514ED3C(struct GameListNode *head, s32 id, void *extra) {
    calls=calls*10+2;
    if(head!=(void *)&effect || id!=(s32)&record || extra) bad=1;
    record.payload.owner=(u8 *)&actor;
    return scenario==5;
}
static void func_1514EC1C(s32 value, s32 owner, s32 mode) {
    calls=calls*10+3;
    if(value!=(s32)&effect || owner!=(s32)&actor || mode!=16) bad=1;
}
int run(void) {
    struct127 *item=&D_800CC2D0[3];
    nextActor.y_position=45;
    nextActor.unk7A=0xFFFA;
    actor.unk124=3;
    for(int i=0; i<3; ++i) {
        u32 payload=i==2 ? 0xC034FEDC : 0x12450009;
        calls=0;
        D_800D154C=&actor;
        D_800D1580=payload;
        actor.unk13C=9;
        item->unk65=i;
        item->immune=4;
        item->unk1CC=2;
        item->unk76=99;
        releaseHeldObject();
        check(!bad && calls==(i!=0) && actor.unk13C==(i ? 0 : 9));
        check(item->immune==(i ? 20 : 4) && item->unk1CC==(i==2 ? 45 : i ? -15 : 2));
        check(item->unk76==(i ? (u16)(0xFFFA+payload) : 99));
    }
    *(void **)((u8 *)&nextActor+0x2F4)=&effect;
    for(scenario=0; scenario<6; ++scenario) {
        u8 flags=0xA0 | (scenario&1);
        calls=0;
        actor.interaction_state=scenario!=0;
        actor.unique_id=scenario==1 ? 12 : 13;
        actor.unk1D4=scenario==2 ? NULL : (void *)&effect;
        record.payload.owner=(u8 *)&actor;
        record.payload.identity=13;
        record.payload.preset=3;
        record.flags=flags;
        record.context=198;
        record.slot=222;
        record.duration=-6;
        submitOwnerBoundEffect(&record);
        check(!bad && calls==(scenario<3 ? 0 : scenario==3 ? 1 : scenario==4 ? 12 : 123));
        check(record.flags==(scenario==2 ? flags : flags|1));
        check(record.duration==(scenario==2 ? -6 : -1));
    }
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "named"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-math-errno", "-fno-strict-aliasing",
               "-xc", "-", "-o", exe], cwd=ROOT, input=h.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "passed")
