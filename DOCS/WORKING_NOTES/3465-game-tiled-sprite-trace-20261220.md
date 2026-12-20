# Note 3465 - Tiled sprite trace and frame recovery

This continues [Note 3464](3464-game-tiled-sprite-investigation-20261220.md). The production stub for `func_1509629C` remains unchanged. No match credit.

## Reproduce the comparison

From the consumer root with the local US retail image and Unicorn installed, pass one relocated big-endian MIPS function to the tool in commit `fa09b73c`.

```sh
python -m tools.experiments.tiled_sprite_trace conker/build/game-query-1509629C-n1371-private/order1405193.bin
```

The harness compares the return cursor, stack restoration, texture calls, initialized descriptor fields and the full packet buffer in 4,096 cases. It controls the texture helper at 0x15094F70. It does not test texture lookup, rendering or gameplay. The early draft `initial13720.bin` failed case 27. That clipped second-column case and a deliberate mutation of the S origin are regression checks. All 79 selected tests passed.

## Private results

| Candidate | IDO setting | Frame | Words | Same-position retail words |
| --- | --- | ---: | ---: | ---: |
| order1405193 | Standard | 344 | 422 | 179 |
| order140548 | Standard | 344 | 421 | 33 |
| profile141848 | Additional `-Wo,-norlodrstropt` | 344 | 422 | 203 |

All three passed the MIPS comparison. The standard 422-word candidate also reproduced 933,712 bytes of normalized retail trace data under 32-bit GCC at both -O0 and -O2. The trace SHA-256 is `52d1f0b521794282f3675ba46290ac5692f5c8e46ce43d5cd5884b06335beb8f`. The two 422-word candidates use different sources. The alternate setting uses the same source as order140548 and changes the loop spills. No Makefile changes or guards were installed.

## Remaining differences

Keep the tile descriptor at SP+224 and compare the early register lifetimes. Retail holds the texture pointer in s0 and flags in s1 before the tile loop. The alternate build spills the pointer to SP+348 immediately. Its outer branch also returns to a different instruction offset. Resolve these differences in C before considering any scheduling adjustments. Exclude clip1409195 and derivatives without assignments to fullWidth and fullHeight. They read uninitialized values.
