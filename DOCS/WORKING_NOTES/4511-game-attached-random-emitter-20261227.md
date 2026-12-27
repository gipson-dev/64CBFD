# Game attached random emitter

[emitRandomAttachmentEffect](../../conker/src/game/generated_10CD70.c#L471) (`func_150E06D8`) now emits 101 words and all 17 relocation sites directly. All 24 guards from [Note 2726](2726-game-attached-random-emitter-guarded-match-20261126.md) are retired, including the inserted owner reload. The separate zero alignment word completes the 102-word slot.

Returning immediately for a missing attachment restores the owner reload at offset 0x38. Declaring the variant before the parameter pair and storing the final random range in a local recovers the 112-byte frame layout. The two integer draws still execute in their original order. The final float draw now explicitly precedes reading the player index for submission.

## Verification

- Run `python3 -B scripts/verify-attached-random-emitter.py` after building. It checks raw bytes and relocations against production, compares the bound body and alignment word against the ELF and US reference, then exercises the guest and dispatch window.
- Both private and installed checks passed 256 cases per stream with all 101 words reached. The 96 dispatch cases covered 32 child calls per stream. Three additional return-value checks confirmed the caller ignores the callback result.
- A private adaptation of the Note 2726 native harness used the current actor header and updated mutation patterns. All 4,096 cases per profile passed at -O0, -O2 and -O3 with UBSan and LTO type checking. Eleven negative controls failed as intended.
- Variant coverage is limited to table entries 0 and 1. The helpers are modeled. Neither the complete parent nor hardware gameplay was exercised.
- Focused Make preserved the complete 13-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Duplicate recipe warnings remain. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,394 guard rows remain across 1,008 Game, 57 Init and one Debugger function.
