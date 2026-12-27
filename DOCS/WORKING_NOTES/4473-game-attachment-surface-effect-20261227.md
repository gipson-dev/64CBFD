# Attachment surface effect matches directly

[emitAttachmentSurfaceEffect](../../conker/src/game/generated_E8090.c#L46) (func_150BABE0) now emits all 259 words and 27 relocations directly. This retires the four guards from [Note 2555](2555-game-attachment-surface-effect-guarded-byte-match-20261118.md).

The retail IDO build evaluates the inline draws in the required order and places the cached angles at sp+0x44 and sp+0x48 in the original 208-byte frame. C leaves argument evaluation order unspecified. Other compilers still draw the floating sample before each duration and explicitly sequence the three child draws for the color byte and the high and low variant bits.

## Verification

With tools at a8e69b25 and a linked US build, run `python3 -B scripts/verify-attachment-surface-effect.py` from the repository root. The script recompiles the current source and checks the installed object and retail bytes. Both direct callers select 0 or 1. The 896 guest cases visited 257 words. The two instructions for unsupported selectors at offsets 0xA4 and 0xA8 were checked by byte comparison alone. The caller tests passed 640 cases and the constructor wrapper passed 128 cases.

The native fixture now takes the installed body and uses the current void return type of func_15165F80. Each of -O0, -O2 and -O3 passed 448 cases with strict aliasing and UBSan. All 12 negative controls were detected. Service behavior is modeled. The checks exclude unspecified descriptor and output bytes and do not establish gameplay behavior.

The private six-function object and all 1,475 production object hashes matched the previous build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,194 guard rows cover 1,026 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
