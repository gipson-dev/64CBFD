# Init actor sound dispatch - 2026-12-31

[dispatchActorSound](../../conker/src/init_EB00.c#L1081) (func_10010FFC)
now matches all 115 words and six relocation sites directly from IDO.
A u16 input accounts for the entry mask. Assigning both audio results
to the handle and returning once recovers the register lifetime and
64-byte frame. The camera path sends the original volume to the direct
sound service. The positional path uses three quarters of the volume
and scales the range with actor size.

The [shared declaration](../../conker/include/game/actor_sound.h) replaces
inconsistent prototypes in functions.h and four Game files. All nine
Game calls pass zero as the handle. The dispatcher interprets the opaque
actor pointer as struct127. All five rebuilt objects are byte-identical.

The [verifier](../../scripts/verify-actor-sound-dispatch.py) checks raw,
fitted, linked and retail bytes, all nine call sites and the empty guard
set for this symbol. The guest model covered 109 of 115 words in 776
cases. Private SDK32 tests passed 2,160 Init, 1,447 Game and 772 caller
cases per profile at -O0, -O2 and -O3 with UBSan. Audio helpers were
modeled. No gameplay or hardware test ran.

All 1,475 production object hashes, ELF, map, binary and progress CSV
were unchanged. All 5,919 linked functions match without address drift.
The ledger contains 66,359 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
