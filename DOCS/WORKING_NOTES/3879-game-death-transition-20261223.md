# Death transition - 2026-12-23

func_1507CD64 starts an actor's death transition. Of the 18 routines making 29 direct calls, 16 are C and two remain in assembly (func_1505E874 and func_1507D754). No aligned address literal appeared in the decompressed image. Eight source files needed corrected void declarations. Their rebuilt objects stayed identical.

Only reason 9 can replace a pending transition with a different reason. The multiplayer counter applies to the first 16 slots on the initial transition. After dispatching the actor and identity byte, the routine reads the state pointer again. It selects an animation and transition from 17 cases, clears health and motion, temporarily switches the current actor for cleanup and handles the slot-zero sound selection using unsigned remainder.

## Verification

IDO emitted 253 words in a 96-byte frame with 33 relocations. The ledger now has 93,958 rows. The 24 guards on this function account for scheduling, register allocation and a branch displacement. Binding the first table at 0x8009B690 moved the compiler's table for func_1507DF10 to relative offset 0x44. Two guards retain its retail address 0x8009B884. All 17 and six table targets respectively matched retail. Stale-input checks rejected 52 guard mutations.

Retail, raw compiler MIPS and padded MIPS each passed 2,774 guest cases including state replacement, null pointers and immediate reason arguments from callers. The tests ran func_1507C8E0 and instrumented other helpers. Native 32-bit tests passed 4,896 cases each at -O0 and -O2 and detected changes to the slot boundary and sound selection. Gameplay and rendering remain untested.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,823 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 228 remaining assembly functions occupy 191,268 bytes with 89 frames for further review.
