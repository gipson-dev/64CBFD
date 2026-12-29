# Game link trail clipping and taper

[clipAndTaperLinkTrail](../../conker/src/game/generated_100810.c#L366) (func_150D3FD4) now emits 153 of 203 words directly. Both walks of the ring use NEWER_SAMPLE to add the scaled index to the sample base. At word 95 IDO now emits retail's addu v1,t3,t0. Word 189 also reverses the two addends, but the taper loop still needs its existing scheduling correction there. No other raw word changed. The 144-byte frame and eight relocations are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-link-trail.py` in WSL. The [verifier](../../scripts/verify-link-trail.py) checks the two address calculations, guard coverage and bindings, linked and retail bytes, callback slot D_8008A284[1] and the dispatcher call and delay slot at 0x15147898.

Replayed the [Note 3917](3917-game-trail-clipping-20261223.md) tests against the new raw and fitted objects. All 1,200 MIPS cases matched the original 213,440-byte trace, including 600 via the dispatcher. Native 32-bit builds reproduced the trace at -O0 and -O2. Both builds rejected changes to the length limit and strict crossing comparison. Motion helpers were modeled. Visual gameplay was not tested.

Independent fitting reproduced the entire 12-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
