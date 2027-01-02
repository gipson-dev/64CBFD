# Linked quad count reload

At f06765a32 the linked quad update still needed 88 guards. The paired
IDO profile now emits 668 of 754 words directly in
[func_150E1D14](../../conker/src/game/generated_10EF60.c#L133).
With `-Wo,-norlodrstropt`, the branch at +0x7C0 uses the common count
reload and the delay slot at +0x7C4 is a nop. These are the only two
changed words. The other 86 guards remain. The default object still
supplies func_150E1AB0 and func_150E28DC because the alternate profile
also changes them. Both isolated wrappers keep their original profile.

The [quad regression](../../tools/tests/test_game_quad_update_150e1d14.py)
in tools commit 83e75dd3 checks both recovered words before deriving the
remaining ledger. It compared raw and retail execution for 1,024 cases
covering 749 words and 8,804 calls. Native O0 and O2 each matched 512
cases and produced the same 220,980 output bytes. Three deliberate
mutations changed the output. No live gameplay test ran.

The private fitted object, ELF and binary matched production. The map
matched after path normalization. Targeted Make preserved the 1,475
object hashes, ELF, binary, map and progress CSV. All 5,919 linked
functions matched. The 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.

The compiler screen now selects the paired profile for this routine
and the joint spray from Note 5441. All six screen tests passed.
Replaying both symbols confirmed controls of 86 and 34 differences.
