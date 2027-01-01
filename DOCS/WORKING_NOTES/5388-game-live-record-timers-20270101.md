# Live record timer setup

[updateLiveRecordGeometry](../../conker/src/game/generated_1B0740.c#L274)
initializes the timer pointer on the same line as the do loop. This
lets IDO finish loading the tick count and timer end addresses before
the timer base. The raw comparison against the previous source found
changes only at 0x9C, 0xA0 and 0xA4, including their relocations.
All eight neighboring functions stayed fixed. The 252-word dispatcher
now emits 229 words directly. Its two eleven-row loop comparisons and
the final flag aging loop still use 23 guards.

Run python3 scripts/verify-live-record-dispatch.py to verify all three
address bindings, the remaining ledger and the complete object. The
3,332 guest cases exercised every word. The 64 caller cases and 128
connected cleanup cases reached the full caller window and cleanup
routine. Native 32-bit runs passed 780 cases and 12 negative controls
per profile at -O0, -O2 and -O3. Several providers were modeled.
No full rendering, heap or gameplay test was run.

A separate screen of 1,370 command comparison variants including
controls left both guards in func_150DF920. The new loop screen
identified potential gains in func_1502DF38 and func_1517D7B0.
Neither has received credit.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5393-private.
