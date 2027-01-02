"""Check the Init node recycler with 32-bit pointers and the original struct layouts."""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1] / "conker"
layouts = (ROOT / "include/structs.h").read_text()
source = (ROOT / "src/init_8F90.c").read_text()
node = layouts.index("struct struct54 {")
manager = layouts.rindex("typedef struct {", 0, layouts.index("} struct147;"))
entry = source.index("void func_10009BE4(struct54 *arg0) {")
program = """
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
typedef struct struct54 struct54;
"""
program += layouts[node:layouts.index("\n};", node) + 3] + "\n"
program += layouts[manager:layouts.index("} struct147;") + len("} struct147;")]
program += """
static struct147 D_800406A0;
#define D_800406A4 (*(struct54 **)&D_800406A0.unk4)
#define D_800406B0 D_800406A0.unk10
static s32 D_8003C8E0, calls;
static void func_150AD770(void) { calls++; }
"""
program += source[entry:source.index("\n}", entry) + 2]
program += """
static int check_lists(void) {
    func_10009BE4((struct54 *)1);
    if (calls != 1 || D_8003C8E0 != 0x0F000004) return 1;
    for (int n = 1; n <= 8; n++) {
        for (int i = 0; i < n; i++) {
            for (int f = 0; f <= 6; f++) {
                struct54 active[8] = {0}, spare[6] = {0};
                u32 result = 0;
                for (int j = 0; j < n; j++) {
                    active[j].unk4 = j ? &active[j-1] : NULL;
                    active[j].unk0 = j+1 < n ? &active[j+1] : NULL;
                }
                for (int j = 0; j < f; j++) {
                    spare[j].unk4 = j ? &spare[j-1] : NULL;
                    spare[j].unk0 = j+1 < f ? &spare[j+1] : NULL;
                }
                D_800406A4 = active;
                D_800406B0 = f ? spare : NULL;
                active[i].unkC = (s32)&result;
                active[i].unk8 = 0xf1234567u + i;
                func_10009BE4(&active[i]);
                if (calls != 1 || result != 0xf1234567u + i) return 2;
                struct54 *prev = NULL, *p = D_800406A4;
                for (int j = 0; j < n; j++) {
                    if (j == i) continue;
                    if (p != &active[j] || p->unk4 != prev) return 3;
                    prev = p;
                    p = p->unk0;
                }
                if (p) return 4;
                prev = NULL;
                p = D_800406B0;
                for (int j = 0; j <= f; j++) {
                    struct54 *want = (!f || j == 1) ? &active[i] :
                                     &spare[j ? j-1 : 0];
                    if (p != want || p->unk4 != prev) return 5;
                    prev = p;
                    p = p->unk0;
                }
                if (p) return 6;
            }
        }
    }
    return 0;
}

/* Freestanding Linux i386 entry so this check needs no multilib libc. */
__attribute__((force_align_arg_pointer))
void _start(void) {
    int status = check_lists();
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(status) : "memory");
    __builtin_unreachable();
}
"""

with tempfile.TemporaryDirectory() as folder:
    binary = Path(folder) / "recycler"
    for flags in (["-O0"], ["-O2"], ["-O3"], ["-O2", "-flto"]):
        subprocess.run(["gcc", "-m32", "-nostdlib", "-static", "-ffreestanding",
                        "-fno-stack-protector", "-fno-strict-aliasing", *flags, "-x", "c",
                        "-", "-o", binary], input="#include <stddef.h>\n" + program,
                       text=True, check=True)
        subprocess.run([binary], check=True)
        print(*flags, "253 cases passed")
