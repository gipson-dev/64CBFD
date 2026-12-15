# 3092. Resource record conversion

December 15, 2026 · `func_15004FE0` · `conker/src/game_32490.c`

The original slot starts at ROM offset `0x32490` and spans `[0x15004FE0, 0x15005270)`. The placeholder differed in 147 of 164 words. The recovered C emits all **161 instructions** directly, including the unreachable instruction at `0x15005168`. Three zero alignment words complete the slot. No guards, compiler flag changes or assembly replacements were needed.

## Record layout and ownership

The exact caller `func_1500E470` passes its saved argument in the delay slot at `0x1500E510`. It calls `func_150127B0` next without consuming the return. The converter returns the number of records processed. Adding an explicit signed argument and return declaration to `game_3B920.c` preserved the caller's entire padded object.

The loader requests the three path components `12, level, 3` from `func_1502B7F0`. The returned size is divided by 24 as an unsigned value. The old commented sketch treated the input as an array of pointers. Retail loads the six floats directly from each contiguous 24-byte record.

`allocate_memory` receives the count times 20 and arguments `1, 1, 0`. The function publishes the resulting pointer and count after that call. It releases a non-null source even when the size is less than one record. The global output stays allocated.

| Output offset | Value |
| --- | --- |
| `0x00`, `0x02`, `0x04` | First three floats truncated to signed halfwords |
| `0x06` | Zero |
| `0x08` | Fourth float squared in single precision and converted to an unsigned word |
| `0x0C` | Fifth float truncated to a signed halfword |
| `0x0E`, `0x10` | First float plus and minus the fourth float, truncated to signed halfwords |
| `0x12` | Sixth float truncated to a signed halfword |

Writing the first operand before the fourth in the sum fixed the last two load-order differences. The frame is 56 bytes. The original count is kept separately from the loop's remaining count.

## Verification

- The stock three-stage compiler, padder and assembler recipe matched all seven relocation sites across five placements and 15 GNU links. The caller and all three helpers have exact production slots.
- Guest tests covered 480 combinations of level, record count and trailing bytes, a null empty resource and five larger magnitudes. The modeled conversion tests cover the unsigned retry and invalid fallback. Out-of-range values were kept out of the native C casts. Two additional guest cases check the writes before null input and null output faults. These cases preserve the retail assumption that buffers exist for positive counts.
- The guest executed 160 of 161 instructions. The first coverage assertion incorrectly identified word 97 as skipped. Word 97 executes in the delay slot of the unconditional branch at word 96. The alternate route jumps straight to word 99. The corrected test checks the instructions and the actual gap at word 98.
- The 32-bit native fixture checked 484 cases, including output boundaries, allocation arguments, input release and the published results. Both isolated and installed runs passed 95 tests and rejected 15 deliberate mutations. Shared checks fingerprinted 11,361 unchanged tools and fixtures. No Claude review was needed.
- Production Make compiled two units and scheduled zero compiler calls on a second dry run. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes across 720 owners stayed fixed.
- The entire ELF matched the independent prediction without exclusions. The 454 changed bytes comprise 452 code bytes and 2 bytes of symbol size metadata. Seven negative controls tested the prediction.
- The five sampled generated host routines remain empty. These guest and native fixtures model helper calls. Gameplay and hardware behavior remain unverified. The host Release build and saves were untouched.

Baseline commits `2b1877e2` (consumer) and `3514fa47` (tools).

Production ELF SHA-256 `ef63ea887f9737fee20709c4d55e0f11309627ab07dbd413a1de5dde17112fb0`

Private archive SHA-256 `0878c6a7c2f4c9a085ea621a4588d05e362a0d91bd1c60d4a2fa2a7c2e0707e7`

## Recount and next step

Total **5,054 / 5,527 (91.44%)**, Game **4,381 / 4,854 (90.26%)**, Init **492 / 492**, Debugger **181 / 181**. Zero address drift. Of 473 remaining differences, 197 more matches reach 95%.

Next, check the six call sites for `func_1500AF08` in `game_36680.c`. Five callers and the shared helper `func_151EF610` already match. The remaining caller is `func_1500B3B0`. The target still differs in 182 of 187 words.
