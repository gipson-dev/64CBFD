# Game weighted emitter - 2026-12-28

[emitWeightedEventChildren](../../conker/src/game/generated_113D60.c#L1117) (func_150E9178) now matches 139 of 153 words directly, up from 99. Computing the payload address before the random call restores the saved integer registers without moving a payload read across the call. Declaring the child after the payload pointer places the 60-byte record at SP+0xA4. Fourteen guards remain for the 248 versus 240 byte frame, a pair of independent address instructions and floating-point register allocation.

[The verifier](../../scripts/verify-weighted-emitter.py) compares the unpatched owner against an isolated compile. Raw and retail MIPS executions agreed across 216 cases with modeled callbacks. They cover strict distance and accumulator boundaries, two weighted descriptors, duration residues and allocation failures. The two reserved child ranges have unspecified contents. The named SDK32 copy fixture passed under UBSan at -O0, -O2 and -O3 and rejected double consumption at each level.

[Tools ab0aeee3](https://github.com/gipson-dev/64CBFD-Tools/commit/ab0aeee3dc7227a3eb1d2b20ee046aee12ca4da8) uses the shared payload header and split child literal pool. Both test_game_extended_weighted_emitter and test_game_extended_weighted_emitter_guard_match passed, 17 tests in total including 28 stale word and relocation checks. The alias inventory passed at 790 names. The 27 other compact functions, normalized pools and 28 fitted neighbors were unchanged.

Against 954adc4b9 the independent and production links preserved the ELF including all 20,292 symbols, the 1,475 production objects, map, binary and progress CSV. The assembly audit retained 132 entries. The complete 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private drawDebuggerFloat trials using an explicit mask variable and alternative unsigned doubling expressions did not improve the four remaining words. No Debugger change was installed.
