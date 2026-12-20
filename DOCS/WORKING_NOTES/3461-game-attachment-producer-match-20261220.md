# Note 3461 - Attachment particle producer

## Behavior

This completes the private recovery in [Note 2973](2973-game-attachment-particle-producer-private-recovery-20261210.md). The dispatcher func_15147740 selects func_1519D454 through D_8008A23C[3] at ROM 0x22ED08. An invalid owner or identity returns zero. Initial attachment failure keeps the effect alive. Losing an established binding retires the producer and attempts to transfer the preset and list binding. The three alignment bytes in the copied packet remain unspecified in native C.

Emission requires credit strictly above one. The producer interpolates position and scale, discards the oldest entry when the write cursor catches the front and carries the live ring by the owner displacement. The velocity point now has the same three-float type as its source. The neighboring updater retained all its words.

## Match and tests

The compiler emitted 346 of 360 words directly with the original 248-byte frame. Fourteen expected-word guards restore the retail schedule. At words 297?298 the taken-only delay slot loads the same cursor as word 188 and branches to 189. Retail uses a normal branch to 188 with a nop. Both paths load the cursor once on continuation and skip it on exit. Words 129 and 308?318 move the independent 36-byte stride ahead of the owner loads on both paths.

The unguarded candidate passed 16,384 Unicorn comparisons with controlled helpers, 1,950 connected cases with actual interpolation, retirement and copy routines, eight paired-side trap executions, and 1,046 dispatcher cases. The 32-bit native harness passed 4,096 cases at each of -O0 and -O2. The linked regression in tools fe016b98 passed with all 75 selected tests. No live gameplay was exercised.

Predicted, isolated Make and production ELF SHA-256 agree at `8bdc59dc77d5ec4929399e737328b2d19f2aaa72058a0c764abbe6766fae873b`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol-table reorder was needed.
