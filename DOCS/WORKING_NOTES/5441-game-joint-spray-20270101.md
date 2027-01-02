# Joint spray model and identity checks

Starting at c7a9c4cb0, [func_150AE790](../../conker/src/game_DBA60.c#L98)
now emits 225 of 259 words directly. The paired IDO compile uses
`-Wo,-noprecolor` for this function only. The default compile still supplies
func_150AE5B0 and func_150AEDF8, which also changed in the alternate object.

The actor model load and missing-model branch at +0x64 and +0x68 now use
v1. At +0x80 the ordinary branch and its delay slot copy the model to a0.
The previous branch-likely instruction loaded the return address on the
mismatch path. All four new instructions match retail directly. The other
34 guards cover the final particle packet. The 360-byte frame and 28 raw
relocations are unchanged.

## Checks

The [joint spray suite](../../tools/tests/test_game_joint_spray_match.py)
passed against the linked image. Private replay bound each stream's own
relocations and exercised the old raw, paired raw and fitted instructions
across 360 cases each. The guest tests model the helper calls. SDK32
native tests at O0, O2 and O3 covered five attachment states and four
opacity levels. Inverting either the model or identity test failed at O2.
Constant pool, inline owner identity and assembly inventory checks passed.

The private link reproduced the ELF and binary. Its map matched after
normalizing the two output paths. Targeted Make preserved all 1,475
production object hashes, ELF, map, binary and progress CSV. The recount
matched all 5,919 functions. The 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay test ran.
