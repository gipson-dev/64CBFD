# Game actor visibility - 2026-12-31

[updateActorViewVisibility](../../conker/src/game/generated_58F80.c#L1283)
(func_1502E4C4) now emits 309 of 334 words directly, up from 300.
An IDO-only label at the start of the per-view loop groups the camera
and depth-test argument loads. The 144-byte frame and 40 relocation
sites remain. Both compiler profiles preserved all 37 other routines.

The 26 projection guards became 17. IDO loads the default distance limit
before testing the player flag. Retail reads it on the zero path only.
On the other path both construct 100000 and continue at word 169.
The [regression](../../scripts/verify-actor-view-visibility.py) verifies
the exact instruction permutation, relocation moves, address addition
operand order and branch displacement. The two view-command guards
and six loop guards are unchanged. It checks the call at 0x1502BE00
and exercises 36 setups each in the raw and linked code.

The private N747 fixtures ran 2,048 cases each on retail, previous raw,
new raw and fitted code. All actor bytes and recorded helper calls
agreed across the four streams. SDK32 matched 155,648 output bytes at
each of -O0, -O2 and -O3 and caught four deliberate changes. The tests
model external helpers. No gameplay or hardware test ran.

All 1,475 production object hashes, ELF, map, binary and progress CSV
were unchanged. All 5,919 linked functions match without address drift.
The ledger contains 66,308 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
