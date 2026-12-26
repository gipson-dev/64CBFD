# Side effect pair

`initializeSideEffectPair` (`func_1519F3B8`) now compiles directly to 18 retail words and two call relocations in a 32-byte frame. Assigning the constructors directly to the record fields keeps the base at state+0x58 live across the second call. IDO spills and reloads that pointer at SP+0x18. This eliminates the nine guards from [Note 122](122-game-four-word-record-fill-match-20260926.md), including the inserted reload.

Mode 6 publishes the first effect and clears its transition before mode 7 starts. Mode 7 runs even if the first result is null. Its constructor can change the first pair. The final two stores leave those changes intact.

## Verification

- `scripts/verify-side-effect-pair.py` compares the raw IDO slot and relocations and the entire linked Game text against retail. Both direct calls in Game are in [the event dispatchers](3992-game-dual-event-guards-20261224.md) `func_151AA17C` and `func_151AA210`.
- Each image passed 384 MIPS cases covering direct entry and both callers, two stack alignments, null and aliased returns, helper mutations and caller-saved register clobbers. Event receivers and constructors are modeled. Gameplay remains untested.
- The installed 32-bit C passed 100 cases at each of -O0, -O2 and -O3. Negative controls changed the first mode and each transition clear. All three failed as expected.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,965 of 5,246 direct matches. Across all sections 4,564 of 5,919 (77.11%) match without word guards. The other 1,355 C functions use 93,731 guard rows.
