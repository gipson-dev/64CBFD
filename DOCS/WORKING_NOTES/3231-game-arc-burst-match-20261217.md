# 3231 - Arc burst

`func_150FCA30` invokes `func_150FCBC0` with indices 0, 1 and 2. The callee rejects larger byte indices and null points. The table at `D_800D9AA0` holds three pointers. The neighboring query still uses its first entry and compiles identically.

The midpoint effect draws its radius before its intensity. An early C version put both draws in the argument list and matched under IDO, but the native test exposed a different evaluation order. A separate statement now sequences the draws explicitly. Each burst wraps its angle to one byte, computes horizontal offsets from the point radius and chooses a vertical offset from the point height.

## Verification

- IDO produced 215 instructions in a 200-byte frame with 24 relocations and no word guards. Raw, postprocessed and padded instructions match. Five link layouts agreed with independently assembled retail code. All ten neighboring functions retained their code and relocations, including four assembly inclusions.
- The three caller sites, five helper slots, signed arc pairs and six floating constants match retail. Across 128 cases, MIPS replay compared retail, raw, postprocessed, padded and linked code. Helpers were simulated. Checks cover the draw sequence, arguments, initialized packet fields and early exits. The 210 executed instructions exclude four unsigned conversion corrections and the divide-by-zero trap. The intensity is 200 through 255 and all three arc divisors are positive.
- Native 32-bit C passed at -O0, -O2 and -O3 and caught six mutations. The sibling port has a generated implementation. No port changes or gameplay tests were made.
- Private and production Make agreed with the predicted ELF across 1,455 objects. The other 5,947 function bodies and 189,088 protected bytes stayed unchanged. Production ELF SHA-256 is `e92b870046291cc916cd9f90f39fd1f51360d168ddc4cd848fe8f0f6e1d7f4db`.

The recount gives 5,195 / 5,527 overall (93.99%) and 4,522 / 4,854 Game (93.16%). Another 56 matches reach 5,251.
