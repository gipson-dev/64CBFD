# Note 3418 - Angle spring output

## Behavior and reachability

The aligned JALs at ROM 0x145E24 and 0x145E44 come from func_1511896C and func_1511898C. Both pass an actor pointer and supply actions 0 and 3 respectively. Neither consumes a return value. The aligned scan found no other direct references.

The signed low ten bits of the packed word at actor offset 0x3C give the angular extent. Phases 0 and 3 hold the endpoints. Phases 1 and 2 approach zero and the extent respectively. Four halfwords in each 12-byte sound record distinguish departure and arrival in both directions. The blocking check preserves the old angle for channel output while retaining the updated velocity. Category 2 uses the signed angle directly. The output calculations assume a nonzero extent.

## Byte comparison

IDO emitted all 350 words directly with a 112-byte frame. The slot spans ROM 0x145E5C through 0x1463D3. No word guards or build changes were needed. Both callers and the other neighboring text and relocations remained intact.

Tools commit `357720e7` exercises 640 cases with controlled helper returns, including both extent signs, wrapping, damping, sound choice, blocked motion and channel output. MIPS emulation and freestanding 32-bit GCC at -O0 and -O2 passed. All 32 linked regression tests passed. Live gameplay and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `9d30276946af1e98c523eb2f60a62108468e77626d3bfc311d3d7f3e06dd238e`. The prediction accounts for 10 reordered symbols in four groups. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,370 / 5,513 (97.41%). Game 4,697 / 4,840 (97.05%). All 143 remaining differences are in Game with zero address drift.
