# Game plane-side predicate - 2026-12-28

[isOnNonpositivePlaneSide](../../conker/src/game/generated_CDE80.c#L879) (func_150A2E4C) now emits 21 of 38 words directly, up from 18 in [Note 709](709-game-plane-side-predicate-match-20261002.md). Reading each signed origin through its own record field avoids indexing across separate scalar members. Reordering the two pairs of coefficient assignments recovers words 17, 19 and 24. Seventeen guards remain for floating-point allocation and scheduling.

Retail overwrites the fourth argument with the adjusted second coordinate minus origin2. The actor and view callers both pass a third coordinate, which the predicate ignores. The comparison includes equality. No changes were made to the callers, profile, record layout or assembly.

[Verification](../../scripts/verify-plane-side.py) checks both direct call sites, the linked slot and all guard words. Unicorn executed retail and unguarded IDO code on 1,024 finite cases each, checking return, argument home, stack pointer and record. An independent binary32 calculation supplies expected results. Native 32-bit builds at -O0, -O2 and -O3 passed the same cases and rejected both a strict comparison and use of the incoming fourth argument. This covers the predicate directly, without a gameplay or hardware claim.

Against 02c5f7858 all 27 other raw functions retained code and bindings in both owner profiles. All 806 native names verified. The full Make plan, 1,475 fitted objects, independent and production ELF with 20,292 symbols, map, binary and progress CSV matched the baseline. All 5,919 linked functions match without drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
