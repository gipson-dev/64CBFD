# Game actor child state - 2026-12-28

[finishActorChildState](../../conker/src/game/generated_AC030.c#L646) (func_1507FEA0) now emits 48 of 61 words directly with a 24-byte frame. All eight relocations match at the original offsets. The guard count falls from 15 to 13 since [Note 2023](2023-game-actor-child-state-finisher-guarded-match-20261102.md).

The state address is formed after the null and marker checks, avoiding pointer arithmetic on a missing child. The byte countdown shares a temporary with the later tick reads. Unsigned arithmetic preserves MIPS wraparound even for extreme signed ticks. The limit comparison remains signed. Reset can change the child pointer, so the subsequent timer clear must reload it.

Four guards at +0x20 through +0x2C replace the former six at +0x28 through +0x3C. IDO hoists the address addition ahead of the marker branch. Retail places it after the countdown load. The branch and its likely delay slot move together with the same destination. Nine register differences remain in the count, timer and child reload. No guards move relocations or change the function size.

[Regression](../../scripts/verify-actor-child-state.py) checks both linked caller slots and their calls at US ROM offsets 0x50CD4 and 0x7A50C. Raw and retail code passed 3,460 guest cases each with modeled callbacks. The SDK32 native harness passed 1,156 cases per profile at -O0, -O2 and -O3 with undefined behavior checks and rejected four controls. These checks cover both signed tick extremes and child replacement.

The other 15 raw functions retained bytes and relocations against 4cd2d073e. Independent linking and production preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. Verified 812 native symbols and seven effect definitions. All 5,919 linked functions match without drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
