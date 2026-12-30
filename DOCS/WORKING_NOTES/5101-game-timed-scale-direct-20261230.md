# Game timed scale direct match

[updateTimedScale](../../conker/src/game/generated_1E30A0.c#L127)
(`func_151B5E94`) updates scale and movement and triggers sound 0x502
at the threshold. [Note 2203](2203-game-timed-scale-callback-guarded-match-20261108.md)
describes the guarded match.

Separating the sine result from the scale calculation and reading the
stored scale on the alternate path recovers the register lifetimes.
A folded jump after the scale stores keeps them ahead of the movement
call. IDO emits all 78 words with 13 relocation sites and a 72-byte
frame. Both neighbors retain their raw bytes and bindings.

Run `python3 -B scripts/verify-timed-scale.py`. The verifier checks
4,488 guest cases, 168 alias pairs, 482 fault pairs, 288 caller cases
and 288 connected helper cases. Native checks cover 1,512 cases each
at -O0, -O2 and -O3 with 12 negative controls.

The private and production links reproduced the baseline ELF. All
1,475 production object hashes remained unchanged. All 5,919 linked
functions match with zero drift. The 67,108,864-byte US ROM matches
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
