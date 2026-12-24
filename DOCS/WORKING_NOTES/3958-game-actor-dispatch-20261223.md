# Actor dispatch and bomb callback ABI - 2026-12-23

Run `python3 -B scripts/verify-assembly-inventory.py --callers`. Of 23 open Game frames, 13 have direct Game JAL sites and 11 have aligned entry addresses in the 189,088 verified Game data bytes. func_15073FA0 has both. All ten without direct sites have a data reference. An address alone does not establish a caller. Interior words are counted separately for func_15000AD0 (39), func_15079B30 (18) and func_151D3480 (6). Preserve those targets during conversion.

## Indirect call sites

In func_1504A730, interaction state selects D_80086014 at 0x1504AB2C unless actor flags at +0x25C include 0x200 or the pointer is null. A second block at 0x1504AC50 reads D_800B0DF0->unk4A and calls via D_8008600C at 0x1504AC70 for a nonzero index. The bases differ by eight bytes. Synthetic inputs exercise these shared words.

| Target | Data address | Interaction index | Second index |
| --- | --- | ---: | ---: |
| func_150ED748 | 0x8008608C | 30 | 32 |
| func_150CE740 | 0x80086090 | 31 | 33 |
| func_150BDB70 | 0x800860A4 | 36 | 38 |
| func_150C3230 | 0x800860AC | 38 | 40 |

Run `python3 -B scripts/verify-150bdb70-ride.py` with Unicorn and IDO. The check executes both retail dispatch blocks through the delay slots, validates a0 and ra at the targets and exercises three skip cases. The ride body passed 432 cases each for raw IDO and retail. The other three target checks stop at entry. No claim about which indices occur during gameplay. The separate caller func_15022998 accepts only 4 and 27.

## Bomb handoff

Run `python3 -B scripts/verify-150c3230-bomb.py` with Unicorn. The interaction block enters the entire 836-byte routine with a 96-byte frame. Nine service hooks isolate its behavior. Retail and linked passed 400 cases each including held and released actors, restoration from a one-based owner, animation IDs, speed damping, cancellation, timeout and pulse selection. Five mutations failed. A separate experiment repeating the event 11 immediate in its branch delay slot had identical effects, so the verifier also checks bytes independently.

func_1506AC8C in generated_97AA0.c forwards a pointer. The bomb passes sp+0x3C containing owner pointer, three floats and the current holder index as a word. Preserve the original holder pointer for cleanup even when state 5 clears the index. Events 11 and 14 precede removal. game_EF410.c now declares the pointer ABI, the null payload for event 6 and the actor argument for func_150C3230. The bomb remains assembly. Next compare raw C against the guest cases and object layout before any conversion credit.

Private padding and production Make preserved the checked 80-byte literal pool, all 1,475 objects, ELF, map, progress and binaries. All 5,893 converted functions match. US ROM SHA-1 remains 4cbadd3c4e0729dec46af64ad018050eada4f47a. No guard or sibling port changes.
