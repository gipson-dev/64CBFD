"""Check the production ribbon fade loops against an indexed reference."""
from pathlib import Path
import subprocess
import tempfile

SOURCE = Path(__file__).resolve().parents[1] / "conker/src/game/generated_E1280.c"
text = SOURCE.read_text().split("Gfx *func_150B4710(", 1)[1].split("\n}", 1)[0]
loops = text[text.index("initializeRibbonFade:"):text.index("output = func_15142E24")]
locals_c = "\n".join(line for line in text.splitlines()
                    if line.strip().startswith(("u8 ", "s32 "))
                    and ("Factor;" in line or line.strip() == "s32 index, previous;"))
program = """
#include <stdint.h>
typedef uint8_t u8;
typedef int16_t s16;
typedef int32_t s32;
struct record { uint16_t opacity; };
struct ring { u8 capacity; int8_t tail, head; };
struct fade { u8 flags, fadeInCount, fadeInStep, fadeOutCount, fadeOutStep; };
static void apply(struct ring *owner, struct fade *profile, struct record *entries) {
    s16 remaining;
""" + locals_c + loops + """
}
int main(void) {
    u8 values[] = {0, 1, 3, 8, 255};
    for (int n = 2; n <= 9; ++n)
    for (int h = 0; h < n; ++h)
    for (int t = 0; t < n; ++t)
    for (int f = 0; f <= 6; f += 2)
    for (int a = 0; a < 5; ++a)
    for (int b = 0; b < 5; ++b) {
        struct ring ring = {n, t, h};
        struct fade fade = {f, values[a], 179, values[b], 253};
        struct record entries[9];
        for (int i = 0; i < 9; ++i) entries[i].opacity = 999;
        apply(&ring, &fade, entries);
        for (int i = 0; i < 9; ++i) {
            int expected = 999;
            int forward = (i + n - t) % n;
            int backward = (h + n - 1 - i) % n;
            int span = (h + n - t) % n;
            if (i < n && (f & 2) && forward < (span ? span : n)
                    && (!values[a] || forward < values[a]))
                expected = (forward * 179) & 255;
            if (i < n && (f & 4) && backward < n - 1
                    && (!values[b] || backward < values[b]))
                expected = (backward * 253) & 255;
            if (entries[i].opacity != expected) return 1;
        }
    }
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "fade"
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run(["cc", "-std=c99", opt, "-x", "c", "-", "-o", exe],
                       input=program, text=True, check=True)
        subprocess.run([exe], check=True)
        print(opt, "28,400 ribbon fade cases passed")
