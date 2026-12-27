# Actor burst and trails direct match

emitActorBurstAndTrails (func_150BBB5C) emits all 587 instructions and 58 relocation sites directly from generated_E8C10.c. The caller in game_A9D90.c ignores the return value.

The final particle pair uses the actor spread at offset 0x150 as the left multiplier. IDO now puts the random product in f8 and the spread in f18 at zero-based words 481 and 482. IDO still reads the spread after the random call. C itself does not specify operand evaluation order. Naming the initial burst count draw separately preserves the 624-byte frame. Both word guards are gone.

## Verification

Run python3 -B scripts/verify-game-actor-burst.py under WSL. It compares the raw IDO slot and relocations to production, then binds the references and checks both the ELF and retail bytes at ROM offset 0xE900C.

- The guest oracle passed 274 cases covering all 587 words and checked saved registers, event arguments, observations and public memory.
- The native SDK32 fixture passed 384 cases each at -O0, -O2 and -O3 with strict aliasing and UBSan. Its mark layout and trail and sound callbacks follow the installed declarations.
- These finite checks model helper calls. They do not establish live gameplay behavior.

The independent object including its eight neighbors and the private ELF were byte-identical to the baseline. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,343 remaining guards cover 1,089 Game, 57 Init and one Debugger function.
