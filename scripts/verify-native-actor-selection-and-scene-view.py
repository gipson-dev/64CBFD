"""Compare the SDK32 slot selection and view rendering with retail traces."""
from pathlib import Path
import runpy
import sys
import tempfile
import subprocess as sp

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

if not __debug__:
    raise SystemExit("Enable Python assertions")
from tools.tests.test_game_round_robin_slot_match import NATIVE
from tools.tests import game_round_robin_slot_oracle as slots

guest = runpy.run_path(str(ROOT / "scripts/verify-actor-selection-and-scene-view.py"))
rom = (ROOT / "conker/conker.us.bin").read_bytes()
views = guest["exercise"](rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880], rom[0x1000:0x1000+164048])
game = ROOT / "conker/src/game"
selector = (game / "generated_B3020.c").read_text()
start = selector.index("s32 func_1508C9CC(void) {")
body = selector[start:selector.index("\n}", start)+2]
rows = []
for case in slots.native_cases():
    result, memory = slots.reference(slots.fixture(case))
    cursor = slots.read(memory, slots.CONTEXT+0x1702, 1)
    rows.append("{%d,%d,%d,%d,0x%Xu,%d}" % (case.cursor, case.count, case.mask, case.pattern, result, cursor))
slot_program = '#include "cbfd_function_names.h"\n' + NATIVE.replace("CASES", ",\n".join(rows)).replace(
    "func_1508C9CC()", "selectNextEligibleActorSlot()").replace("SOURCE_BODY", body)

source = (game / "generated_13D350.c").read_text()
source = source[:source.index("\n}", source.index("Gfx *func_1510FEA0("))+2]
program = '#include "cbfd_function_names.h"\n' + source.replace("extern ", "")
program += """
static const u32 cases[][27] = {
""" + ",\n".join("{" + ",".join(str(v)+"U" for v in row) + "}" for row in views) + """
};
static Gfx dl[10];
static Player13D350 players[4];
static Record13D350 records[4];
static int view, pitch, yaw, roll, limit, step, clear, filled, error;
static void check(int ok) { if (!ok) error = 1; }
Gfx *func_151106A8(Gfx *p) { check(p==dl+1); step=1; return p+1; }
Gfx *func_15110544(Gfx *p,s32 x,s32 y,s32 r,s32 b,u8 red,u8 green,u8 blue) {
    if (clear && step==1) check(!x && !y && r==320 && b==240 && !red && !green && !blue);
    else check(filled && x==7 && y==6 && r==300 && b==210 && red==22 && green==28 && blue==27);
    step++;
    return p+1;
}
s32 func_151108C4(f32 x,f32 y,f32 z,f32 a,f32 b) {
    check(x==3+view && y==-5 && z==9 && a==pitch && b==yaw);
    return limit;
}
static Gfx *render(Gfx *p,f32 x,f32 y,f32 z,f32 a,f32 b,f32 c,s32 n) {
    check(x==3+view && y==-5 && z==9 && a==pitch && b==yaw && c==roll && n==limit);
    return p+1;
}
s32 func_1501A490(Gfx *p,s16 v,s32 a,s32 b,s32 c,s32 d) {
    check(v==view && !a && !b && !c && !d);
    return (s32)(p+1);
}
static int run(void) {
    static u8 scene[9] = {[8]=2};
    D_800B0DF0 = scene;
    D_800891D8[2] = render;
    D_800DBFF0 = (u8 *)players;
    D_800BE628 = records;
    D_800BE620 = 320; D_800BE624 = 240;
    for (int i=0;i<480;i++) {
        const u32 *row = cases[i];
        view = row[0];
        int angle = (s32)row[1];
        pitch = (180-angle+1080)%360-180;
        yaw = (1080-angle-10)%360;
        roll = (angle+175+1080)%360-180;
        D_80082FA4 = D_80082FA6 = view;
        D_800BE635 = clear = row[2];
        D_800C35EA = row[3]; D_800C3681 = 1;
        D_800C3682 = filled = row[4];
        limit = row[5];
        players[view].x=3+view; players[view].y=-5; players[view].z=9;
        players[view].pitch=players[view].yaw=players[view].roll=angle;
        D_800DCDE0[view].yaw=10; D_800DCDE0[view].roll=-5;
        records[view].top=6; records[view].bottom=210;
        records[view].left=7; records[view].right=301;
        for (int j=0;j<10;j++) dl[j].words.w0=dl[j].words.w1=0xCCCCCCCC;
        if ((u32)(renderSceneView(dl,1)-dl)*8 != row[6] || error) return 1;
        for (int j=0;j<10;j++) {
            if (dl[j].words.w0!=row[7+2*j] || dl[j].words.w1!=row[8+2*j]) return 2;
        }
    }
    return 0;
}
""" + START
program = program.replace("D_800DCDE0[]", "D_800DCDE0[4]").replace("D_800891D8[]", "D_800891D8[3]")
program = program.replace("D_800891BC[]", "D_800891BC[1]").replace("D_800DBEA8[]", "D_800DBEA8[1]")
with tempfile.TemporaryDirectory() as tmp:
    for name, unit in (("view", program), ("selector", slot_program)):
        exe = Path(tmp) / name
        for opt in ("-O0", "-O2", "-O3"):
            sp.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
                   cwd=ROOT, input=unit.encode(), check=True)
            sp.run([exe], check=True)
            print(name, opt, len(views) if name=="view" else len(rows))
