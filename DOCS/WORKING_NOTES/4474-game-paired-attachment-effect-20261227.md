# Paired attachment effect matches directly

[emitPairedAttachmentEffects](../../conker/src/game/generated_11C2B0.c#L859) (func_150F03F8) now emits all 251 instructions and 38 relocations directly. This retires the eight guards from [Note 3251](3251-game-paired-attachment-effect-match-20261218.md).

The header enters scope after the direction calculation. The integer position and scale array enter scope after the first effect handle is saved. IDO places the size and length draws at sp+0x8C and sp+0x90 and saves the count at sp+0x88. The fixed intensity expressions consume a random draw even though the result is always 255. The IDO build evaluates those calls left to right. Other compilers use explicit statements to preserve the same ten draws on the active path.

## Verification

With tools at 31c6ab3b, run `python3 -B -m unittest -v tools.tests.test_game_paired_attachment_effect` from the repository root after building. All three tests passed. They check the two caller sites, joint indices, constants, call sequence, linked retail bytes and an independent unpatched compilation using the Make command.

The private replay compared 128 cases across retail, raw, padded and linked code. All call transcripts agreed with the archived fixtures. The runs visited 249 of 251 words. Duplicate loads at word indices 16 and 21 were verified by byte comparison. The native fixture passed at -O0, -O2 and -O3 and detected all six mutations. Helpers are modeled and gameplay was not tested.

The private 44-function object and all 1,475 production object hashes matched the previous build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,186 guard rows cover 1,025 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
