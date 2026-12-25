"""Run the installed effect bodies against SDK32 and basis-position reference cases."""

from pathlib import Path
import re, struct, subprocess, sys, tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_random_basis_position_oracle as basis
from tools.tests import game_actor_effect_selector_15070f60_match_native as actor
from tools.tests import (
    game_actor_effect_selector_15070f60_match_interfaces as interfaces,
)
from tools.tests import game_map_burst_emitter_1510558c_native as burst

if not __debug__:
    raise SystemExit("Enable Python assertions")

names = '#include "cbfd_function_names.h"\n'


def body(unit, symbol):
    source = (ROOT / "conker/src" / unit).read_text()
    return re.search(r"^void " + symbol + r"\([^;{}]*\) \{.*?^\}", source, re.M | re.S)[
        0
    ]


# Reuse the finite basis corpus and byte fences from game_random_basis_position_native.
def check_basis(output):
    source = body("game/generated_17CAF0.c", "func_1514F808")
    symbols = dict(integer=0x150ADA20, floating=0x150ADA68, direction=0x15143874)
    oracle = basis
    rows = []
    for c in oracle.cases():
        if c.phase or c.out_index < -1 or c.mutation & ~7:
            continue
        initial = oracle.fixture(c)
        expected, calls, dest = oracle.reference(initial, c, symbols)
        before = [oracle.read(initial, oracle.OWNER + i * 4) for i in range(16)]
        after = [oracle.read(expected, oracle.OWNER + i * 4) for i in range(16)]
        vector = [oracle.read(expected, dest + i * 4) for i in range(3)]
        angle, radius, *_ = calls[2][1]
        u = lambda values: ",".join("0x%Xu" % v for v in values)
        rows.append(
            "{{%s},{%s},{%s},0x%Xu,0x%Xu,0x%Xu,%d,%du,%du,0x%Xu}"
            % (
                u(before),
                u(after),
                u(vector),
                c.scale,
                c.rng,
                c.unit,
                c.out_index,
                c.mutation,
                angle,
                radius,
            )
        )
    prefix = "typedef unsigned char u8;typedef short s16;typedef int s32;typedef unsigned int u32;typedef float f32;\n"
    prefix = (
        names
        + prefix
        + r"""
struct Case{u32 before[16],after[16],vector[3],scale,rng,unit;s32 out_index;u32 mutation,angle,radius;};
static const struct Case cases[]={ROWS};
struct Packet{u32 pre[4];f32 basis[16],vector[3],other[3];u32 post[4];};
static struct Packet packet,expected;
static const struct Case *current;
static u32 calls,bad;
static f32 fl(u32 v){union{u32 u;f32 f;}x;x.u=v;return x.f;}
static u32 ub(f32 v){union{u32 u;f32 f;}x;x.f=v;return x.u;}
__attribute__((noipa)) s32 func_150ADA20(void){
 if(calls++!=0)bad=1;
 if(current->mutation&1){packet.basis[10]=3.25;packet.basis[1]=-7.;packet.basis[4]=2.;}
 return (s32)current->rng;
}
__attribute__((noipa)) f32 func_150ADA68(void){
 if(calls++!=1)bad=1;
 if(current->mutation&2){packet.basis[10]=-2.5;packet.basis[7]=11.;packet.basis[2]=13.;}
 return fl(current->unit);
}
__attribute__((noipa)) void func_15143874(s16 angle,f32 radius,f32 *first,f32 *second){
 if(calls++!=2||(u32)(s32)angle!=current->angle||ub(radius)!=current->radius||first==second)bad=1;
 if(current->mutation&4){packet.basis[1]=17.;packet.basis[5]=-5.;packet.basis[9]=.75;}
 *first=(angle-128)*.125f;*second=(64-angle)*.25f;
}
""".replace("ROWS", ",".join(rows))
    )
    suffix = r"""
static void(*volatile invoke)(f32*,f32,f32*)=func_1514F808;
int run(void){u32 i,j;u8 *a=(u8*)&packet,*b=(u8*)&expected;
 if(sizeof(void*)!=4||sizeof(f32)!=4||__builtin_offsetof(struct Packet,basis)!=16)return 9;
 for(i=0;i<sizeof(cases)/sizeof(cases[0]);i++){
  current=&cases[i];for(j=0;j<sizeof(packet);j++)a[j]=(u8)(j*29+i*13+90);
  for(j=0;j<16;j++)packet.basis[j]=fl(current->before[j]);
  for(j=0;j<sizeof(packet);j++)b[j]=a[j];
  for(j=0;j<16;j++)expected.basis[j]=fl(current->after[j]);
  if(current->out_index==-1)for(j=0;j<3;j++)expected.vector[j]=fl(current->vector[j]);
  f32 *out=current->out_index==-1?packet.vector:packet.basis+current->out_index;
  calls=bad=0;invoke(packet.basis,fl(current->scale),out);
  if(bad||calls!=3)return 1;
  for(j=0;j<sizeof(packet);j++)if(a[j]!=b[j])return 1;
 }
 return 0;
}
void _start(void){int status=run();__asm__ volatile("int $0x80"::"a"(1),"b"(status):"memory");__builtin_unreachable();}
"""
    for opt in ("-O0", "-O2", "-O3"):
        for bad, code in enumerate(
            (source, source.replace("random & 255", "random & 127"))
        ):
            binary = output / "basis"
            flags = "-m32 -std=c11 -msse2 -mfpmath=sse -mstackrealign -fexcess-precision=standard -fno-builtin -fno-strict-aliasing -ffp-contract=off -ffreestanding -static -fno-stack-protector -fno-pie -no-pie -nostdlib -Wall -Wextra -Werror -fsanitize=undefined -fsanitize-undefined-trap-on-error -Wl,-e,_start"
            subprocess.run(
                [
                    "cc",
                    opt,
                    *flags.split(),
                    "-Iconker/include",
                    "-xc",
                    "-",
                    "-o",
                    binary,
                ],
                input=(prefix + code + suffix).encode(),
                cwd=ROOT,
                check=True,
            )
            assert subprocess.run([binary]).returncode == bad
    print("Basis", len(rows), flush=True)


with tempfile.TemporaryDirectory(dir=ROOT / "conker/build") as tmp:
    out = Path(tmp)
    check_basis(out)
    fragment = burst.source.SPEC["fragment"].split("void func_1510558C(")[0]
    # The native fixture uses MapParticlePoint131F30 for the SDK three-float argument.
    fragment = (
        names
        + "typedef MapParticlePoint131F30 struct17;\n"
        + fragment
        + body("game_131F30.c", "func_1510558C")
        + "\n"
    )
    with patch.dict(burst.source.SPEC, fragment=fragment):
        print(
            "Burst", burst.native_checks(out)["cases_each_positive_profile"], flush=True
        )

    path = ROOT / "conker/src/game_981E0.c"
    image = (ROOT / "conker/conker.us.bin").read_bytes()
    start = 0x2D4B0 + 0x70F60
    with (
        patch.object(actor, "SELECTED", path),
        patch.object(interfaces, "SELECTED", path),
        patch.object(
            actor, "variants", return_value=[struct.unpack_from(">180I", image, start)]
        ),
    ):
        head, code, support, count, excluded = actor.prepare()
    assert code.strip() == body(path.name, "func_15070F60").strip()
    for opt in ("-O0", "-O2", "-O3"):
        binary = out / "actor"
        command = actor.native_command(opt) + [
            "-fstrict-aliasing",
            "-flto",
            "-fno-builtin",
            "-xc",
            "-",
            "-o",
            binary,
        ]
        subprocess.run(
            command,
            input=(names + head + "\n" + code + "\n" + support).encode(),
            cwd=ROOT,
            check=True,
        )
        subprocess.run([binary], check=True)
    print("Actor", count, "excluded out-of-range coordinate casts", excluded)
