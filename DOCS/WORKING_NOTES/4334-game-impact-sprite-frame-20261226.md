# Selected impact sprite frame and schedule

[Note 2147](2147-game-selected-impact-sprite-and-frame-match-20261107.md) used 21 guards for func_1518C69C. The native alias is spawnSelectedImpactSprite. Five-float rows restore the address additions before and after construction. Repeating the height conversion allows the compiler to eliminate the temporary and emit a 248-byte frame directly. Initializing remaining first restores the lifetime store order.

106 of 109 instructions now match directly. Three guards at +0x10C through +0x114 move the independent 20-byte stride load ahead of the owner mark and signed index reload. The mark must still precede the reload. All six calls retain their relocations and the eight neighbors keep their raw instructions and relative relocations. Independent padding with jtbl_800A7410 reproduces the complete fitted object. The existing PairVec warning at line 244 remains.

Run python3 -B scripts/verify-game-impact-sprite.py after linking. The verifier recompiled the owner and checked the three-word rotation, 1,304 cases per body with all 109 instructions visited, and 96 connected helper cases. The linked and retail paths passed 443 fault cuts and 16 dispatch cases through D_8008A450[1]. The native SDK32 fixture passed 796 cases per profile across three profiles and rejected 16 incorrect variants. The allocator, copy, query and low-level emitters use bounded providers. No full parent or gameplay run.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,393 guard rows remain across 1,202 functions, including 1,141 Game, 59 Init and two Debugger routines.
