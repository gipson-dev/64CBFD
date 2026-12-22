# Direction basis construction - 2026-12-22

## Direction inputs and output order

func_15146078 rejects the zero vector without writing either output. For a direction on one coordinate axis, it returns the two other positive unit axes in coordinate order. Otherwise it builds a seed with two unit components and chooses the divisor from the nonzero coordinates. It crosses the seed with the input to obtain the second output, crosses that result with the input to obtain the first, then normalizes them in place.

The retail expression is sensitive to the magnitude of the input. For (2, 2, -2) the seed is (1, 1, -1). The two cross products vanish. Both normalization calls fail, but the helper still returns one. The C implementation preserves this behavior. The caller scan found eleven direct calls from seven C and three assembly routines, including two calls in func_15199C34.

## Verification against b3728649

Unsigned component indices and integer zeros in the axis assignments recover the original IDO allocation and constant loads. All 148 words (592 bytes) match with four call relocations and no guards. The complete padded game_16EE20 object matched before installation.

The MIPS harness compared both vectors and surrounding bytes against independently evaluated single-precision operations for 729 inputs, including signed zeros, parallel seeds and zero divisors avoided by the index swap. The 32-bit native harness exercised every integer triple from -16 through 16 per coordinate at two optimization levels. It checked the return value, unchanged outputs on rejection, positive coordinate axes, perpendicular unit vectors and the exceptional parallel cases. All 71,874 calls passed and eight deliberate changes failed. Triangle and emitter regressions passed.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only the direction routine's language classification changed in the aggregate and Game CSVs. The linked recount gives 5,578/5,578 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
