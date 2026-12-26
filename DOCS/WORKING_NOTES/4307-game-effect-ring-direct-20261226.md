# Actor effect ring update directly from C

[Note 2656](2656-game-actor-effect-ring-update-guarded-byte-match-20261123.md) recorded a 256-word raw body for `func_15196748` (`updateActorEffectRing`). IDO now emits all 257 retail instructions, the 56-byte frame and all 15 relative relocations under the original -O2 -g3 profile. The former 256 CSV rows included 225 identity checks and 31 rows that changed the output. None remain.

Indexing the records directly recovers the base and cursor operand order. The forward pass reuses the flags value for the byte mark and reloads the flags before the backward pass. The unsigned sum narrows to a byte, and the remaining count decrements in the loop condition. The reverse pass scales the previous mark before advancing. Keeping each set of cursor updates on one source line matters under -g3. Splitting them exchanged the shift and cursor step at offsets 0x220 and 0x2A0.

The raw function grew by four bytes, shifting subsequent compiler symbols and relocation offsets. The owner manifest now pins the updated raw layout. All 68 neighboring functions retained their bytes and relative relocations. The complete fitted object was byte-identical. The adjacent constructor from [Note 4306](4306-game-actor-preset-guards-20261226.md) retains eight guards.

Run `python3 -B scripts/verify-game-effect-ring.py`. Fresh compiler output, fitted object, independently resolved ELF bytes and the US reference agree. The tests cover 604 guest cases, four alias cases, 76 caller cases through the complete 100-word parent, and 312 access fault prefixes. Native SDK32 passed 604 cases at each of -O0, -O2 and -O3 and rejected ten negative controls at -O2. Helper calls are modeled. No live gameplay was tested.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,673 guard rows remain across 1,225 functions, including 1,164 Game, 59 Init and two Debugger routines.
