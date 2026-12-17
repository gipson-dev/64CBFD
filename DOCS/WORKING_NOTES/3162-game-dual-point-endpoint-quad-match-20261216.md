# 3162. Dual-point endpoint quad

On 2026-12-16, `func_1518EB10` in `generated_1BA1D0.c` replaced its three-word placeholder. IDO emits all 273 retail words directly with a 184-byte frame. No word guards, compiler flags or Makefile changes were needed. The file now has 54 of 61 functions byte-exact.

## Two entries with identical code

The original US image contains the same 1,092 bytes at offsets `0x1BBFC0` and `0x1C50C0`. The callbacks occupy separate addresses in different files. Slot 6 of `D_80089E1C` points to `func_1518EB10` at `0x80089E34`. Slot 9 points to `func_15197C10` at `0x80089E40`. Both source bodies stay separate so the linker preserves both destinations.

The callback asks for the view's vertex buffer, copies the template twice when the buffer is fresh and returns null on allocation failure. It interpolates the far endpoint and computes an offset perpendicular to the segment and the camera ray at each end. Zero-length cross products produce a zero offset. The callback writes the four vertex positions and clears their flags.

## Verification

- The direct object, padded object and original assembly reference agree at five link placements, including all five relocation sites. All 60 neighboring functions and the literal pools stayed fixed. The same four pre-existing IDO pointer warnings appear in both compilations.
- Both current test runs passed 372 tests. The shared endpoint suite now exercises both table entries. The new entry passed 640 guest runs, including the dispatcher window, covering every instruction. Five mutations were detected. Native tests ran 40 cases each at `-O0` and `-O2`. These tests cover allocation failure, fresh and reused buffers, a changed second copy destination and degenerate geometry.
- The ordinary production build compiled one file. Its ELF and map matched the isolated build. The complete ELF matched the independent assembly link and baseline prediction with zero exclusions. The delta comprised 796 bytes of code and 2 bytes of symbol size. The other 1,454 objects and 5,947 named functions stayed fixed. All 189,088 protected bytes across 720 data owners matched.
- Both tools checks passed. The separate tools checkout was preserved. The sampled PC-port output still has an empty callback and its active build provenance is unverified. No host files, Release build or saves changed. No gameplay claim is made.

## Recount

Total **5,126 / 5,527 (92.74%)**, Game **4,453 / 4,854 (91.74%)**, Init **492 / 492**, Debugger **181 / 181**. With zero address drift and 401 different functions, 125 additional matches reach 95%.

- ELF SHA-256 `880e17845c7da6c4dbc07fc9ef8be8425faa8127f1650613c2efa0aac4477221`
- N528 private build evidence SHA-256 `c0c0e7e108fb8a9c20134b61087ff4deed268e9123ab942669d615794f9c3eeb`

## Uncredited ribbon work

`func_15197148` remains a separate private experiment. Its dispatcher-compatible draft uses byte pointers at the interface and a typed display-list cursor for each packet. It now matches the 556-word length, 312-byte frame, ten exposed stack locations and all seven call positions, including the copy at word 490. It still differs at **418 words**, down from 442. A second experiment with a different C pointer signature has 404 differences.

Each draft passed 1,120 guest comparisons, six mutation controls and 144 native cases per optimization level. The five-stage builds preserved all 68 neighbors and the literal pools. Both leave the camera relocations at words 47 and 48 instead of 45 and 46. Continue from the byte-pointer draft and check floating-point register lifetimes. Neither draft is installed or counted.
