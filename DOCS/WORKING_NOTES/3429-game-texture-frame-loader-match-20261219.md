# Note 3429 - Texture frame loader

## Behavior and reachability

func_150950D4 returns the advanced display-list cursor. The wrappers func_15094F70 and func_15094FE8 populate D_800D2C90. The flare and scrolling quad paths pass their own 12-byte descriptors. The cursor is now a Gfx pointer across these callers. The two separate caller objects are byte-identical to their baselines.

The routine resolves image identifiers below 0x10000000 through func_1510D0EC. Static descriptors force frame zero. The sentinel 0x80000000 bypasses frame advancement. The four lookup tables at D_8009DEB0 through D_8009DEBC determine transfer rounding, shifts, row bytes and load size. Format 5 adds a second intensity tile with an unshifted upper T. Indexed textures load the inline palette and set D_800D2C9C.

## Byte comparison

The unpatched C function emits 346 words with a 144-byte stack frame. All 1,384 bytes match ROM 0xC2584 through 0xC2AEB after relocation. No ledger entries were added. The predicted, isolated Make and production ELF SHA-256 is `3256465a13de225896cfe876dd757d48326576e74cc8a6ab7017f7578b12168b`. Fourteen symbol positions changed. Checks preserved 5,925 other named functions, neighboring relocations and 189,088 protected bytes.

Tools commit fb4fe852 adds an independent command model. All 768 cases passed in linked MIPS and native 32-bit GCC at -O0 and -O2. The resolver was mocked. All 43 linked regressions passed, along with the scroll quad guest and native checks. The ring submission harness passed 1,572,864 cases per optimization profile and detected all 12 negative controls. Live graphics and hardware remain untested.

Total 5,381 / 5,513 (97.61%). Game 4,708 / 4,840 (97.27%). All 132 remaining differences are in Game with zero address drift.
