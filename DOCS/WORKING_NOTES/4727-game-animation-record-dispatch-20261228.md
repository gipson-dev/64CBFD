# Game animation record dispatch - 2026-12-28

[dispatchActorAnimationRecords](../../conker/src/game/generated_AEB40.c#L807) (func_15083568) now emits 83 of 89 words directly, up from 72 in [Note 1237](1237-game-complete-actor-animation-constructor-byte-match-20261010.md). The 0x68 frame and four relocations match.

Separate locals for the one-based animation ID and the payload at record+8 let IDO -Wo,-nordstore schedule both expressions in retail order. Only this function uses that profile. The first record pointer stays cached while the loop reads the descriptor count after every callback.

The remaining six corrections cover two register assignments. Words 21 and 24 use a2 instead of v0 for the initial pointer. Words 27, 47, 57 and 62 exchange t0 and v1 for the animation ID and payload. Word 57 is newly guarded. Twelve earlier offsets no longer need guards, a net reduction of eleven. Neither call nor any relocation needs a guard.

Run python3 -B scripts/verify-animation-record-dispatch.py from the repository root. All 15,630 guest cases passed and reached all 89 instructions. The tests also covered 24 alias cases, 1,144 fault prefixes, 324 cases with five caller helpers, 276 caller fault prefixes and 384 cases using eight retail animation descriptors. The 32-bit native harness passed 262,400 cases per profile at -O0 and -O2 and rejected three negative controls. The two downstream callbacks are modeled. These checks do not establish gameplay behavior.

Against 0a04cff51, all 31 default raw routines retained code and bindings. The name inventory verified 803 symbols. Only this owner's Make commands changed. Independent and production links preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift and 132 assembly entries remain. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
