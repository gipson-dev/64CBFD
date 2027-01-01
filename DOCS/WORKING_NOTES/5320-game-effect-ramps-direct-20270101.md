# Game effect ramps match directly

[updateEffectColourTransition](../../conker/src/game/generated_1CC440.c#L1268)
(`func_151A24A8`, 78 words) and
[updateEffectLifetimeGrowth](../../conker/src/game/generated_1CC440.c#L1310)
(`func_151A25E0`, 67 words) now emit the retail MULTU operand order.
Capturing the current signed timer inside each product keeps the time operand
first in the instruction. A separate assignment left both swaps in each routine.
The timer reloads after the dimension stores and the one-shot transition remain
in place. Neither function gained a stack frame. Both step relocations remain
at +0x68 and +0xA0.

[The ramp verifier](../../scripts/verify-effect-ramps.py) rejects guard rows
for either callback and compares raw IDO output with fitted code and retail.
It replays the [callback cases](5140-game-effect-ramps-20261230.md) including
step aliases, fault prefixes and all 65,536 timer values in native tests.
The wrong-colour control changes the coefficient index independently of
the spelling of the timer operand.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
