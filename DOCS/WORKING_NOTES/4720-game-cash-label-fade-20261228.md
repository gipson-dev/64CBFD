# Game cash label fade - 2026-12-28

[drawAttachedCashLabel](../../conker/src/game/generated_203E20.c#L289) (func_151D7000) now emits 50 of 51 words directly with six unchanged bindings. This retires nine of the ten guards in [Note 1926](1926-attached-cash-label-guarded-match-20261031.md).

The countdown is a sign-extended halfword in a 32-bit local. Below the fade threshold, narrow its product with the signed rate to a signed halfword before clamping negative values to zero. Otherwise set opacity to 255. IDO now generates the retail branch layout and the signed spill at sp + 0x1A in a 40-byte frame. The sole remaining guard at +0x58 exchanges the two MULTU inputs (t0 and a0). Both operand orders produce the same full product. The color helper consumes the low byte.

[Regression](../../scripts/verify-cash-label-fade.py) checks the fresh owner, fitted bytes, relocation bindings, sole manifest row and linked Game bytes. The current raw and retail streams passed 1,080 guest cases and 38 caller scenarios. The fixture reached all 35 caller words and 50 callback words. The only unvisited word at +0x38 duplicates the lifetime load in the branch delay slot. The accepted path jumps over it and rejected records take the early exit.

The SDK32 fixture passed 76,336 baseline cases per profile at -O0, -O2 and -O3 with UBSan, including every low-halfword product. Nine negative controls were detected in each profile. Native helper fixtures model the word return and mutations. This does not establish gameplay rendering. The native alias inventory passed with 797 names.

Against 538a0b9af all 1,475 fitted objects, the independent link, production ELF including 20,292 symbols, map, binary, progress CSV and full Make plan stayed identical. The assembly audit retained 132 entries. All 5,919 linked C functions match without drift and the 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
