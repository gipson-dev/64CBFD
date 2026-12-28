# Game matrix phase - 2026-12-28

[scaleActorMatrixByPhase](../../conker/src/game/generated_11C2B0.c#L1318) (func_150F1A00) emits all 82 words and their bindings directly under the existing owner profile. This retires all 24 guards from [Note 2396](2396-game-matrix-phase-update-match-20261113.md). The linked total stays fixed.

The selected halfword rate now has a separate unsigned local. The actor flags still give the second pair precedence and the tick product wraps before narrowing to the signed phase. Reading the four-column transform after cosf preserves callback ordering. Only its upper 3 by 3 block changes. With the row and column loops on one line IDO still differed at words 66, 73 and 74. Keeping the nested loops on separate lines recovered the final store and increment schedule under -O2 -g3.

[The live verifier](../../scripts/verify-matrix-phase.py) compares raw and fitted instructions with the US ROM, exercises 480 guest cases and 144 caller cases, and checks the named native definition in six SDK32 UBSan builds. Each ran 480 cases and rejected four controls covering flag priority, rate, transform timing and column count. The native check isolates this function because unrelated owner bodies have declaration, return and unused-variable diagnostics under GCC. The alias inventory passed at 789 names. All 41 other compact functions and normalized pools were unchanged.

Against 677221073 the independent link and production rebuild preserved the ELF including 20,292 symbols, all 1,475 object hashes, production map, binary and progress CSV. The inventory retained 132 assembly entries. The complete 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The separate func_150EB484 trials did not recover the priority-loop branch or the address schedule. Its 23 guards remain intact.
