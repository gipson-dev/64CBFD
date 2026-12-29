# Init nearest listener direct match - 2026-12-28

[queryNearestListenerSpatialAudio](../../conker/src/init_EB00.c#L1201)
(func_100114D0) now emits all 85 words and five relocations directly
under the existing listener profile. This removes all four guards from
[Note 4666](4666-init-nearest-listener-scheduling-20261228.md).

The last listener index and the scan cursor have disjoint lifetimes.
A local union lets IDO assign both to v0. The code copies the last index
to the loop limit before assigning the pointer. Each read uses the active
member. Moving the result declaration after nearest preserves the helper
output at sp+0x5C in the original 120-byte frame.

## Verification

The [listener verifier](../../scripts/verify-init-nearest-listener.py)
requires an empty guard set and compares the fresh compiler body to the
fitted object, linked ELF and US image. Both MIPS streams and each native
profile (O0, O2, O3) passed 320 cases covering tied distances, overflow
in the squared distance, optional outputs and scaled volume. Mutations
to tie handling, the loop limit and scaling failed as expected.
The spatial volume tests passed 144 dispatch cases and 1,048,576 SDK32
cases per profile. The sound selector passed 7,020 cases per stream.
The audio helper is modeled. Playback was not tested.

A scan of aligned JAL instructions in the US function slots found 11
sites in nine callers, including func_150F20F0 and func_151C2050 in Game.
This static check does not exclude indirect calls. The 53 other functions
kept their compiler bodies and relative bindings in the default,
no-unroll and listener builds. Existing IDO pointer warnings remain.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 850 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
