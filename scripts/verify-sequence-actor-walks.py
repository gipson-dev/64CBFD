"""Exercise three sequence actor walks against retail code, models and SDK32."""

import itertools
import re
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler

from tools.experiments import game_sequence_actor_reset_1501ea18_match as reset_build
from tools.tests import game_sequence_1501df04_caller as caller
from tools.tests import game_sequence_1501df04_oracle as finish
from tools.tests import game_slot_actor_refresh_oracle as refresh
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SRC = "src/game/generated_49D30.c"
SLOTS = [
    ("func_1501DE18", 236, 17),
    ("func_1501DF04", 344, 30),
    ("func_1501EA18", 544, 49),
]


def guest(out):
    check_compiler({"build/" + SRC + ".o": SLOTS})
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code, data = sections[".game"][1], sections[".game_data"][1]
    assert (code, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    # The camera model reads these two floats at import time.
    offset = 0x969C4 - 0x82B20
    assert data[offset : offset + 8] == rom[0x23B484:0x23B48C]
    (out / "original-constants.bin").write_bytes(data[offset : offset + 8])
    with patch.object(reset_build, "O", out):
        from tools.tests import game_sequence_actor_reset_1501ea18_match_model as reset

    def words(entry, n):
        return struct.unpack_from(f">{n}I", code, entry - 0x15000000)

    a, b, c = words(refresh.ENTRY, 59), words(0x1501DF04, 86), words(reset.ENTRY, 136)
    counts = [0, 0, 0]
    seen = set()
    for case in refresh.cases():
        initial = refresh.fixture(case)
        machine = refresh.Oracle(a, initial, case).run()
        refresh.check(machine, initial, case)
        seen.update(machine.visits)
        counts[0] += 1
    for args in itertools.product(
        range(2), range(2), range(2), range(4), range(2), range(2), range(2), (0, 8)
    ):
        case = finish.Case(*args)
        expected = finish.reference(finish.fixture(case), case)
        m = finish.Oracle(b, case).run()
        assert (finish.public(m.memory), m.calls) == expected and m.r[
            29
        ] == finish.STACK + case.phase
        seen.update(m.visits)
        counts[1] += 1
    linked = caller.real_refresh(
        dict(
            rom=rom, raw_words=b, retail_words=struct.unpack_from(">86I", rom, 0x4B3B4)
        )
    )
    assert linked["cases"] == 16
    for case in reset.cases():
        m = reset.run(c, case)
        seen.update(m.visits)
        counts[2] += 1
    print(counts, linked, flush=True)
    for name, size, _ in SLOTS:
        addr = int(name[5:], 16)
        missing = sorted(pc - addr for pc in set(range(addr, addr + size, 4)) - seen)
        # IDO left a duplicate store after the unconditional branch delay slot.
        # The taken BNEL executes the live store and lands beyond the duplicate.
        if name == "func_1501EA18":
            assert c[0x128 // 4 : 0x144 // 4] == (
                0x55400006,
                0xA0400000,
                0x0D44B558,
                0x8FA60028,
                0x10000003,
                0x8FAB0028,
                0xA0400000,
            )
            assert missing == [0x140]
        else:
            assert not missing, name
    assert counts == [918, 512, 608]


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
#include "actor_commands.h"
@setup
SequenceCameraSetup49D30 D_800C3600;
struct108 camera, *D_800DBFF0=&camera;
struct127 D_800CC2D0[25];
_Static_assert(sizeof(struct127)==812,"actor stride");
extern s32 D_800D121C;
__asm__(".globl D_800D121C\n.set D_800D121C,D_800CC2D0+20300");
ActorCommandGates D_800DBFF4;
s32 D_800C35B0[2], D_800C3640[2], D_800BEA08=5, D_800C367C;
u8 D_800C3E78,D_800C3C99,D_800C35C4,D_800C35A9,D_800C3C8D,D_800C3663,D_800C3672;
s8 D_800C3C8A;
u8 D_800C3671,D_800C35C2,D_800C3680,D_800C365A[2],D_800C3A58;
f32 D_800C3674,D_800C3678,D_800969C4,D_800969C8,D_800C3594,D_800C35A0;
s16 D_800C358C[3],D_800C3598[3];
static int slot, target, passes, applied, commands, errors;
void func_150242F8(s32 a,s32 b){}
void func_1501EC38(s32 a){}
void func_15020EC4(s32 a){}
s32 func_150229E4(struct127 *p){return p==D_800CC2D0+target;}
void func_1502178C(void *p,s32 s,s32 n){
    if(p!=D_800CC2D0+target || D_800C3E78!=target || s!=slot || n!=-1) errors++;
    applied++;
}
void func_1501E81C(s32 a,s32 s){passes++; D_800C3C99=0;}
s32 func_100127D0(void){return 0;}
void func_151F2BA8(void){}
struct127 *func_15072208(struct127 *p,s32 n){return 0;}
void func_15060F28(struct127 *p,s32 n){}
void func_1517EE40(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){}
void func_1000E17C(void){}
void func_1512D560(u8 *p,s32 n,void *v){commands=commands*10+n;}
void func_150228E4(s32 s){}
void func_150227BC(s32 s){}
@functions
static int run(void){
    int i, pending, disabled;
    for(slot=0;slot<2;slot++) for(target=0;target<25;target++)
    for(pending=0;pending<2;pending++) for(disabled=0;disabled<2;disabled++){
        applied=passes=commands=0;
        D_800C3640[slot]=target;
        D_800C35B0[slot]=-1;
        D_800C3C99=pending;
        D_800C3671=disabled;
        D_800C3674=1; D_800C3678=2;
        for(i=0;i<25;i++){
            struct127 *p=&D_800CC2D0[i];
            p->interaction_state=i==target || (i&1);
            p->padA4=~0U;
            p->unkB8=p->unkC4=1.0f;
        }
        func_1501DF04(slot);
        if(errors || passes!=1+pending || applied!=passes || D_800C35B0[slot]!=target+5) return 1;
        for(i=0;i<25;i++){
            struct127 *p=&D_800CC2D0[i];
            if(*(u8 *)&p->padA4!=(p->interaction_state?0:255)) return 2;
            p->padA4=~0U;
        }
        func_1501EA18(slot);
        if(commands!=(disabled?0:7906) || D_800C3600.group!=slot) return 3;
        for(i=0;i<25;i++){
            struct127 *p=&D_800CC2D0[i];
            if(*(u8 *)&p->padA4!=(i==target?0:255) || ((u8 *)&p->padA4)[1]!=255) return 4;
            if(p->unkB8!=(i!=target) || p->unkC4!=(i!=target)) return 5;
        }
    }
    return 0;
}
"""


def native(out):
    text = (GAME / SRC).read_text()
    setup = re.search(r"typedef struct \{.*?\} SequenceCameraSetup49D30;", text, re.S)[
        0
    ]
    bodies = "\n".join(
        re.search(r"^void " + name + r"\([^;]*?\) \{.*?^}", text, re.M | re.S)[0]
        for name, _, _ in SLOTS
    )
    path = out / "walks.c"
    exe = out / "walks"
    for mutant in (False, True):
        variant = bodies.replace("limit = 25", "limit = 24") if mutant else bodies
        path.write_text(
            DRIVER.replace("@setup", setup).replace("@functions", variant) + START
        )
        for opt in ("-O0", "-O2"):
            subprocess.run(
                native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                cwd=GAME.parent,
                check=True,
            )
            status = subprocess.run([exe], timeout=10).returncode
            assert status == int(mutant), (opt, status)
    print("200 SDK32 cases and truncated walk control per profile")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        native(Path(tmp))
        guest(Path(tmp))
