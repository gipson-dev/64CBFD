# Game attached emitter direct

[updateAttachedActorEmitter](../../conker/src/game/generated_E7970.c#L43) (func_150BA55C) now matches all 229 instructions directly. This completes [Note 4921](4921-game-attached-emitter-literals-20261229.md).

Reusing the temporary random word and two floating-point samples restores the 264-byte IDO frame. Eleven contiguous retail factors at D_8009FE30 through D_8009FE58 let the compiler assign F26 and F30 directly. The build checks all 22 pool relocation sites and their addends. All 33 private mutations of the constants and addends were rejected.

## Callback order

The first native trial read the radius before the second random call. The provider can update radius through the pointer retained by func_1515C244. Native builds now complete the draw before passing radius to func_15143794. IDO emits the retail order with the draw inside the pitch expression. Native builds also snapshot the two acceleration coefficients before the loop and retain the other named reads.

## Verification

- Run python3 -B scripts/verify-attached-actor-emitter.py after the US build to compare the raw and fitted bodies, callback 82, all 39 relocations, the factor pool and the linked slot.
- Each guest stream passed 1,584 cases with 226 instructions reached, including 80 bounded prefixes without a termination claim. Each dispatcher stream passed 192 cases covering all 45 caller instructions.
- The native fixture passed 752 cases per profile at O0, O2 and O3 with strict aliasing and UBSan. All eleven negative controls failed as expected. Private fixture adaptations account for the recovered frame, variable names and literal expressions.
- Only generated_E7970.c.o changed among 1,475 production objects. All five fitted neighbors match. Symbol and string table ordering accounts for all 246 changed ELF bytes. Binary, map and progress CSV are unchanged.
- The 67,108,864-byte US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 75,856 guard rows comprise 73,005 modifying rows and 2,851 checks. Private evidence is under conker/build/asm-4930-private. No PC-port or gameplay changes are claimed.
