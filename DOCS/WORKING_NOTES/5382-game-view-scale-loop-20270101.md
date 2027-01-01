# Game view scale loop

func_15017640 initializes the six view scales with a pointer walk.
Separating the initial pointer assignment from the loop header lets
IDO emit the high halves of both scale addresses at 0x68 and 0x6C
in retail order. The corresponding low halves and the vector base
registers still require 11 guards. The routine emits 82 words in a
40-byte frame. Its linked slot includes eight bytes of padding.

Run python3 scripts/verify-view-reset.py from the project root.
The verifier checks the current Make profile, replays the exact guard
words and relocations and compares the complete slot with retail.
The three guest streams covered all 82 words across 3,456 cases each.
There were 48 caller cases and 16 connected helper cases using the
original zero routine and projection wrapper. Inner SDK targets were
modeled. The native harness passed 232 cases per profile at -O0,
-O2 and -O3 with five source controls. No gameplay test was run.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5387-private.
