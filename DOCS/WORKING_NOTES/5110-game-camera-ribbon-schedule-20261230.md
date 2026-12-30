# Game camera ribbon schedule

[drawCameraFacingRingRibbon](../../conker/src/game/generated_1D0840.c#L345)
(`func_151A3BE4`) now matches 346 of 619 words directly, up from 284.
The guard count fell from 335 to 273. This removed 86 sites and added 24
where the compiler changed its choice of temporary registers.

The allocator receives space for two vertices per ring entry plus 0xA0
bytes. Calculating the eye address first, keeping the backward index in
function scope and initializing each unsigned byte factor inside its fade
branch recover the retail opening. IDO folds the jump before the fades.
The backward pass still multiplies the existing mark by its factor.

The first 82 instructions now match directly. In the first 124 words, the
only 14 differences are uses of the backward index and sample pointer.
The [schedule check](../../tools/tests/game_ribbon_renderer_151a3be4_schedule.py)
maps those registers and compares the whole opening to retail. It undoes
two temporary register rotations in the suffix and checks the earlier
verified compiler stream by hash. All 14 relocation sites match retail.
The 296-byte frame and 22 neighboring functions are unchanged.

Run `python3 -m tools.tests.game_ribbon_renderer_151a3be4_schedule` from
the repository root under WSL with the owner C path, compact IDO object
and fitted object as arguments. The guest replay passed 1,052 cases and
the connected caller replay passed 2,048 per stream. The 32-bit native
test passed 992 cases each at -O0 and -O2 and rejected 13 mutations.
Twelve stale-word probes also failed as expected.

The private and production links preserved the baseline ELF. All 1,475
object hashes and 5,919 linked matches were unchanged, with zero drift.
The rebuilt US ROM matched 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
