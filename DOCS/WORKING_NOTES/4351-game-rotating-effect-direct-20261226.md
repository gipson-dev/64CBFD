# Rotating effect actor directly from C

[Note 1995](1995-effect-actor-constructor-guarded-match-20261102.md) recovered func_15154884. The native alias is createRotatingEffectActor. Placing the result pointer and a float sample before the descriptor restores the 192-byte frame. The sample holds each of five random draws in sequence. The third draw precedes the position copy and the last two precede the corresponding coefficient reads. IDO emits all 129 words and 17 relocations without the ten former guards.

## Verification

Run `python3 -B scripts/verify-game-rotating-effect.py` from the repository root in the configured Linux environment.

- The sole direct call at 0x150D64D0 passes the expected six arguments and discards the result. Raw and fitted objects agree. The bound routine and linked ELF match the 516 retail bytes at ROM offset 0x181D34.
- The guest model passed 1,028 cases covering all slot bytes, allocation success and failure, mutations during draws, and zero and negative lifetimes. It reached 128 words. The duplicate constant load at +0x38 remains unreachable and is included in byte comparison.
- Native SDK32 passed at -O0, -O2 and -O3. Each profile rejected mutations to rotation scaling, the payload destination and phase. Helpers are modeled. No live gameplay or hardware test.
- All 40 neighboring functions retained their original instructions and relative relocations.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,201 guard rows remain across 1,189 functions, including 1,130 Game, 58 Init and one Debugger function.
