# 3173 – Region particle emitter

2026-12-17 · US Game · `func_151082D0` in `conker/src/game/generated_135780.c`

Slot 38 now matches the complete 226-word retail routine at `0x151082D0..0x15108658` (end exclusive). This replaces a three-word placeholder. Both neighboring functions retained their original bytes, so all three functions in this file are exact.

## Record and dispatch

The 35-word creator `func_15014220` sets bit 2 at offset 0x16 of the source. It passes index 0x26 to `func_15149130` and copies 12 bytes into the new record at offset 0x28. The payload starts with a zero float accumulator, a pointer to the source and a flag byte initially set to 1. The 21-word event callback `func_151087FC` sets bit 0 on event 0x2B and clears it on 0x2C.

The dispatcher `func_15149264` passes the record through `D_8008A4E8[38]` at `0x151492B0`. The pointer at `0x8008A580` agrees with ROM offset `0x22F040`. The callback has no return value.

## Behavior

The first float draw varies the rate, and `D_800BE9A4` scales the increment. If the accumulator exceeds 1.0 the callback checks the enable bit once. With the bit clear it drains whole units without reading the region, drawing more numbers or emitting particles. Exactly 1.0 stays pending.

With the bit set, each attempt takes four float draws and two integer draws. The first two float draws set the five-float extension and particle dimensions. The next supplies an angle. The exact helper `func_1514373C` computes X from sine and Z from cosine using the signed radius. The callback offsets those components by the signed X and Z coordinates. It uses the last float draw to vary Y over the signed height. The two integers control a render flag and secondary alpha.

The kind-2 call to `func_15130280` requests a 188-byte allocation with an embedded 112-byte descriptor. Success triggers a 20-byte copy at offset 0xA8. A failed allocation still consumes one unit.

## Verification

- IDO emitted 226 words and a 264-byte frame. Nine guarded changes adjust only temporary register fields in the flag calculation and factory setup. The other 217 words passed through unchanged. All 20 relocations are unguarded. There are no insertions or omissions. The four literal words use `D_800A2450` at ROM offset `0x246F10`.
- The two padding paths and the original assembly agreed at five placements across 15 GNU links. Each guard rejected both a stale word and a stale relocation. All ten direct call sites resolve to exact functions.
- The raw and retail streams each passed 1,962 model cases with all 226 words executed. The dispatcher passed 384 cases per stream. The region fixture uses separate storage from the guest stack so caller saves cannot overwrite its signed coordinates. All 460 access-boundary comparisons agreed on public memory, calls, observations and floating-point status.
- Another 1,728 cases per stream exercised the original random routines, angle helper, kind-2 factory and copy routine. These runs checked the independent 64-bit seed sequence and the order of the two trigonometric calls. The tests supplied controlled sine, cosine and allocation results. They do not establish the accuracy of the trigonometric library or hardware timing.
- The native SDK32 harness passed 255 vectors each at O0, O2 and O3 with undefined-behavior checks enabled. Ten source and 21 instruction mutations were detected. The isolated and installed selections each passed 411 tests. Project checks passed for the embedded tools and an isolated overlay of the sibling checkout. The integrity check compared 11,439 shared helpers and earlier fixtures by hash.
- Production Make rebuilt one owner. All other 1,454 objects and 5,947 other named functions stayed fixed. All 189,088 protected bytes across 720 owners matched. The independent assembly link, complete prediction and production ELF agreed with zero exclusions. The ELF changed in place by 700 bytes, comprising 698 code bytes and 2 bytes of symbol size. The follow-up dry run requested zero compiler invocations.

The production recount gives **5,137 / 5,527 (92.94%)** overall and **4,464 / 4,854 (91.97%)** in Game. Init remains 492/492 and Debugger 181/181. All 390 remaining differences are in Game. Address drift is zero. Another 114 exact functions reach the 5,251 threshold for 95%.

## Scope and evidence

The sampled host-port definitions were empty stubs. This change applies to the US decompilation. Host build provenance and gameplay remain unverified. Release and saves were untouched.

- Production ELF SHA-256 `9340a39cb990bd4ca33410ffc75a52d612da1a26c9b5a0f3b38be7fd3d602da8`
- Private evidence SHA-256 `a29ab6b0e8c7921e2fa47caeb97d2ab4e1614715e1d488048c62c60272351d09`
- Regression tests in `tools/tests/test_game_region_emitter.py` and `tools/tests/game_region_emitter.py`

The private slot 81 draft for `func_150F5C98` emitted all 296 retail words directly after binding the literal pool. All 23 neighbors stayed fixed. It has no matching credit yet. Verify the source identity, absent attachment path, both transformed points, random order and kind-1 factory call.
