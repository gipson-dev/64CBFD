# Randomized wide packet emitter matches directly

[emitRandomizedWidePackets](../../conker/src/game/generated_17CAF0.c#L2069) (func_151539B4) matches 180 words and 13 relocations without the previous 25 guards. Both callers at 0x150B2AD0 and 0x15156A14 pass a three-float point in the 72-byte input. A single structure assignment replaces the type-punned word copies and the extra volatile read is gone. The fourth trig sample is saved before computing X and Z with the scaled second sample on the left. The 60-byte packet stays at sp+124 in a 184-byte frame.

## Verification

Run `python3 -B scripts/verify-wide-packet-factory.py` from the repository root with the US build present. The verifier compares fresh IDO code and relocations to the fitted slot and checks the bound bytes against the ELF and US image. The guest oracle covers all 256 modes, zero through two submissions, and all 175 non-trap instructions. The five divisor traps are checked by byte comparison.

The 32-bit native harness with UBSan passed 256 modes at each of -O0, -O2 and -O3. It changes the input during the first draw and after submission to distinguish fixed origin and copied bytes from live kind and value reads. Both negative controls failed as expected in each profile. These are modeled calls without live gameplay.

The private 41-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,657 guard rows cover 1,040 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
