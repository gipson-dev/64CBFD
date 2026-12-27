# Game randomized actor effect

[emitRandomizedActorEffect](../../conker/src/game/generated_124920.c#L738) (`func_150F97EC`) now emits all 89 words and 17 relocation sites directly. This retires all 28 guards from [Note 2598](2598-game-actor-randomized-effect-guarded-byte-match-20261120.md), including the inserted reload.

Returning immediately when the pose bank is absent recovers the actor reload. Naming the selected 64-byte matrix and using the first random float directly in the scale expression recovers the remaining schedule with the original 112-byte frame. The actor, byte priority and signed parameter interface is unchanged. Submission still reloads the selector after the random draws and uses unsigned remainders for kind and duration.

## Verification

- Run `python3 -B scripts/verify-randomized-actor-effect.py` after building. It compares a fresh IDO compile with production code and relocations, binds the references and checks the ELF and US reference bytes at ROM offsets 0x126C9C through 0x126DFF.
- Private and installed guest runs covered all 89 words in 768 cases per stream. All 4,298 call boundaries and complete final memory agreed. Native tests passed 768 cases each at -O0, -O2 and -O3 with strict aliasing and UBSan. Incorrect span, signed modulo and lost parameter controls all failed as intended.
- Helpers are modeled. These checks do not exercise gameplay or hardware.
- Focused Make preserved the 17-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,366 guard rows remain across 1,007 Game, 57 Init and one Debugger function.
