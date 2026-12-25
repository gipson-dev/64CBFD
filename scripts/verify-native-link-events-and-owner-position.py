"""Compare the SDK32 link updates and linked-owner position results."""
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

def body(unit, signature):
    text = (ROOT / "conker/src" / (unit + ".c")).read_text()
    start = text.index(signature)
    return text[start:text.index("\n}", start)+2] + "\n"


source = (ROOT / "conker/src/game/generated_1E0560.c").read_text()
link = next(line for line in source.splitlines() if line.endswith("} OwnerPositionLink3F28;"))
program = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static struct102 *removed;
static int calls;
static void func_1516972C(struct102 *owner) { removed=owner; calls++; }
static f32 D_800AA3AC = 3000.0f;
_Static_assert(__builtin_offsetof(struct16,unk10)==16 && __builtin_offsetof(struct16,unk14)==20 &&
               __builtin_offsetof(struct223,unk9)==9, "SDK32 offsets");
""" + link + "\n"
program += body("game_16EE20", "void func_151419D0(u8 *owner")
program += body("game_1FFF60", "void func_151D2E5C(struct16 *owner")
program += body("game/generated_1E0560", "s32 func_151B3F28(u8 *actor")
program += """
static int run(void) {
    union {struct16 record; u8 bytes[64];} owner;
    struct223 event;
    const u32 first=0x80123456U;
    const u32 ids[]={first,0x81002233U,0};
    event.unk0=first; event.unk8=7; event.unk9=11;
    for(int kind=0;kind<2;kind++) for(int cmd=0;cmd<256;cmd++)
    for(int s=0;s<2;s++) for(int t=0;t<3;t++) for(int sel=0;sel<256;sel++){
        u32 second=ids[s], current=ids[t], expected=current;
        u8 selector=sel;
        event.unk4.w=second;
        int drop=cmd==0 && (current==first || sel==event.unk4.ub);
        if(cmd==45 && current==first){ expected=second; selector=11; }
        else if(cmd==45 && current==second){ expected=first; selector=7; }
        calls=0; removed=0;
        if(kind){
            owner.record.unk10=current; owner.record.unk14=sel;
            handleRecordLinkEvent(&owner.record,&event,cmd);
            if(owner.record.unk10!=expected || owner.record.unk14!=selector)return 1;
        }else{
            *(u32 *)(owner.bytes+44)=current; owner.bytes[48]=sel;
            handleEmbeddedLinkEvent(owner.bytes,(u8 *)&event,cmd);
            if(*(u32 *)(owner.bytes+44)!=expected || owner.bytes[48]!=selector)return 2;
        }
        if(calls!=drop || (drop && removed!=(struct102 *)&owner))return 3;
    }
    static union {u32 align;u8 bytes[0x180];} actor,target;
    OwnerPositionLink3F28 *link=(void *)(actor.bytes+0x150);
    f32 *xyz=(void *)(target.bytes+20);
    for(int flags=0;flags<256;flags++) for(int state=0;state<3;state++)
    for(int mode=0;mode<256;mode++){
        actor.bytes[16]=flags;
        link->actor=mode?target.bytes:NULL;
        link->epoch=100; target.bytes[59]=100+(state==2);
        *(s32 *)target.bytes=state!=1;
        xyz[0]=1.5f; xyz[1]=-2; xyz[2]=4;
        f32 out[]={-1,-1,-1};
        int result=readLinkedOwnerPosition(actor.bytes,out,mode);
        if(result!=(!mode || !state))return 4;
        if(actor.bytes[16]!=(!mode?(flags&~8):state?(flags|12):(flags&~4)))return 5;
        if(!mode){if(out[0]!=0 || out[1]!=3000 || out[2]!=0)return 6;}
        else for(int i=0;i<3;i++)if(out[i]!=(state?-1:xyz[i]))return 7;
    }
    if(!readLinkedOwnerPosition(actor.bytes,xyz+1,0))return 8;
    target.bytes[59]=100;
    xyz[0]=1; xyz[1]=2; xyz[2]=3;
    if(!readLinkedOwnerPosition(actor.bytes,xyz+1,1))return 9;
    if(xyz[1]!=1 || xyz[2]!=1 || xyz[3]!=1)return 10;
    return 0;
}
""" + START

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "links"
    for opt in ("-O0", "-O2", "-O3"):
        sp.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
               cwd=ROOT, input=program.encode(), check=True)
        sp.run([exe], check=True)
        print(opt, "786432 link cases, 196608 provider cases, two overlapping outputs")
