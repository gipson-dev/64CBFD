# Visible target selection

func_1505DADC in game_83300.c now uses the five-argument signature declared by generated_90840.c. The Game image has three direct calls and the decompressed image contains no aligned literal pointer to the routine.

| Caller | Call address | Delay slot |
| --- | --- | --- |
| func_15058898 | 0x15058D10 | Store the horizontal range on the stack |
| func_150641D8 | 0x15064270 | Save the actor argument |
| func_1506C460 | 0x1506C8F8 | Set excluded slot to 0xFF |

## Behavior

The scan checks 25 slots, skips the source and excluded actors, and filters inactive, dead and ineligible actors. The initial squared distance limit is 10,000,000 or 40,000 when the exclusion byte is 0xFE. An unstunned actor can replace a closer stunned candidate. Both angle windows wrap at 256. The pitch window includes -16 through +15.

The visibility query starts 80 units above the actor and uses the target minus actor displacement. Only a strictly nearer obstruction rejects the candidate. The function returns 0xFF and leaves the heading untouched if no target qualifies.

## Verification

- IDO produced 179 words with nine relocations and a 240-byte frame. Seventeen guards map saved registers and 22 reorder the same instructions used to prepare the visibility query. The relocation bindings are unchanged. Stale word and relocation checks failed as intended. The project has 94,448 guarded words.
- Retail, raw and padded MIPS ran 900 cases through the three real call delay slots with prepared inputs. The original distance routine ran with controlled angle and collision responses. An independent model checked the call sequence, actor memory, returned slot and heading. There were 376 selections and 524 misses.
- Native 32-bit -O0 and -O2 builds matched all retail traces of the slot, heading and query mask. Tests detected mutations of the pitch cutoff, obstruction equality and stunned preference. Collision internals and gameplay remain untested.
- All 1,475 production objects, ELF, map, decompressed image and 189,088 protected data bytes stayed identical. Only this slot changed language. All 5,846 converted functions match. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The 541-slot inventory leaves 205 routines in assembly totaling 167,048 bytes and 69 frames for review.
