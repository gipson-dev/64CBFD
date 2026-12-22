# Projectile spawn investigation - 2026-12-22

At 4af9dcb2 with tools 0f47c0be, func_151C0698 remains assembly in [generated_1ED0F0.c](../../conker/src/game/generated_1ED0F0.c). The retail slot starts at extracted offset 0x1EDB48 and ends just before 0x1EE5BC. No production change or matching credit.

## Producer and consumer

Both direct calls supply an actor, an optional second actor, a pointer to a 16-byte struct198 filter, a mode byte, slot 255 and context 1. The call at 0x150701A0 in [func_15070144](../../conker/src/game_981E0.c) passes a null second actor and filter type 1. The call at 0x150704CC in [func_15070300](../../conker/asm/nonmatchings/game_981E0/func_15070300.s) fills all four words of a type 3 filter at sp+0x8C. The last store is in the call delay slot.

[The assembly](../../conker/asm/nonmatchings/generated_1ED0F0/func_151C0698.s) selects the alternate ray when actor+0x31C points to an active aim record or the second actor is present. The second actor takes precedence. The ordinary direction is scaled by 0.001. Stage 0x24 suppresses the preliminary query. A false return from func_151C196C skips all allocation and effect work.

The spawn descriptor begins at sp+0xCC. On success memcpy transfers the separate 0xD0-byte payload from sp+0x148 to actor+0x170. The speed is 200, and the crossing timer and remaining lifetime use separate 0.005 constants. The payload contains the filter at +0x70, links at +0x80 through +0x8C, sound handle at +0x90 and query result at +0xCC. See the [lifetime callback](3636-game-projectile-lifetime-20261222.md).

The model effects run even if actor allocation fails, provided the trace succeeded, the model exists, the low nibble at +0x74 differs from 15 and the actor ID is neither 0x77 nor 0x28.

## Private execution evidence

The local scratch directory is conker/build/asm-3626-private. Run spbuild.py, sg.py, scompare.py and smut.py from the repository root under PSBBN with PYTHONPATH=/tmp/cam939deps. The scripts and candidate are private build products. Preserve them during cleanup.

- spawn.c SHA-256 d2c14dfd08d02207c6e2ed9a25f653d68ca0e6d52d9cc8b33a6624968e18756a
- spbuild.py SHA-256 c39dbe43d05b3d539a856b3643100f081541d97aeaa277185a9749087edf3fc3
- sg.py SHA-256 5cf41849820ed83be01a90de53047b6e0f58966c5d39cd96e95c3015f162556a

The guest test relocates the raw IDO output and checks the set of 22 direct targets against retail. It compared 2,160 paired runs across six origin paths, both second-actor choices, five model/ID cases, two stages, three trace/allocation outcomes, two crossing distances and three link eligibility settings. Calls use controlled results. The comparison covers arguments, descriptor and payload bytes, spawned actor memory, stack restoration and saved s0. Both runs start with identical stack fill. This does not establish initialization of unused fields or prove behavior inside callees. The filter fixture is synthetic. Add the precise caller records and additional mode values before adoption.

Changing payload size, attachment size, effect ID, allocation argument, speed and stage comparison caused 1,440, 720, 288, 1,440, 1,440 and 1,080 case differences respectively. The private padder accepted the existing ledger and the 9,232-byte text section matched on both sides of the target. This excludes relocation records and does not establish a linked match.

## Remaining compiler work

IDO emits 666 of 669 words and the correct 0x308-byte frame. After relocation 72 words agree at their actual offsets. SequenceMatcher with autojunk disabled aligns 376 equal words across shifts. Neither measure qualifies the candidate for installation.

| Stack local | Retail | Candidate |
| --- | --- | --- |
| Trace | 0x2A4 | 0x2A4 |
| Origin | 0x260 | 0x260 |
| Direction helper output | 0x218 | 0x218 |
| Payload | 0x148 | 0x148 |
| Descriptor | 0xCC | 0xD0 |
| Attachment header | 0xBC | 0xC4 |
| Integer position | 0xB0 | 0xB8 |
| First model point | 0xA4 | 0xA8 |
| Output pointer pair | 0x5C | 0x60 |
| Live payload spill | 0x48 | 0x4C |

At word 75 retail stores the sine-adjusted Z before branching and reloads the aim pointer in the delay slot. The candidate puts the store in that slot. Preserve the separate alternate origin pointer and signed negative height addition. Next isolate the lower temporary allocation and descriptor extent together. Adding two independent padding words raised the frame to 0x310. Avoid normalizing these differences with a bulk instruction replacement. Native, caller integration, relocation, linked image and production checks remain open.
