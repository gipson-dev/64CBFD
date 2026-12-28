# Game route placement - 2026-12-28

[snapActorToRoute](../../conker/src/game/generated_B3020.c#L1558) (func_15088D58) advances past type-four links, samples the route splines and sets the actor's position and orientation. Testing neighbors[i + 9] directly restores the sentinel comparison operand order. IDO reuses that byte in the two route field accesses. Narrowing the truncated heading to a signed 16-bit turn before subtracting the quarter turn restores the conversion temporary. The stored low halves are unchanged. All three guards are gone. The primary no-unroll profile emits all 118 words with the original 0xA8 frame and relocations.

[Verification](../../scripts/verify-actor-route-snap.py) compares compiler, fitted and retail code at ROM 0xB6208. The 3,890 guest cases reached all 118 words using seven linked helpers and a modeled angle provider. The original parent window passed 48 cases. All 1,608 access fault prefixes agreed and five inputs outside the conversion domain were rejected. Native 32-bit UBSan runs passed 69,414 cases each at -O0 and -O2, including every 16-bit angle. Ten negative controls failed as intended.

The isolated alias compiled under strict native flags. The additional whole-file alias probe allowed three diagnostics reproduced on 17f82ea56 as warnings only for that probe. These concern an unused declaration in func_150896EC, a missing return in func_1508D850 and a possibly uninitialized fraction in func_15086D94. No production flags changed.

All 1,475 production objects stayed identical to 17f82ea56. Both links preserved the ELF including 20,292 symbols. The map, binary and progress CSV stayed identical. The assembly inventory retains 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
