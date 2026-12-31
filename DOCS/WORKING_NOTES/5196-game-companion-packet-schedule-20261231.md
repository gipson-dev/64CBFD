# Game companion packet setup - 2026-12-31

[setupOwnerCompanionEffects](../../conker/src/game/generated_1DF510.c#L252)
(func_151B2690) now emits 167 of 176 words directly, up from 161 in
[Note 4874](4874-game-owner-companion-schedule-20261229.md).
An IDO-only label separates packet header stores from endpoint field
reads. Assigning the first owner pointer after the request flags and
kind leaves the packet private until the first helper call. No call or
endpoint change intervenes. The frame remains 216 bytes, all 22
relocations are identical and the other 17 raw functions are unchanged.

The [companion verifier](../../scripts/verify-owner-companion.py)
checks all nine guard pairs. Retail keeps the actor in s1 and stores
it in the argument slot later. IDO stores the argument and reloads it.
Other differences move intact instructions. Registers, memory and
ordered public reads agree at the first helper. All 384 paired guest
cases passed with all 176 raw instructions reached. The 32-bit native
fixture passed 16,384 cases with modeled helpers. This check excludes
native padding parity and gameplay.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,292 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
