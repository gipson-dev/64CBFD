# 3055. Camera-facing ribbon in `func_151D014C`

On 2026-12-14, N415 replaced the zero-return stub in `conker/src/game/generated_1FA770.c`. The function spans `0x151D014C` through `0x151D08EC`, starting at US ROM offset `0x1FD5FC`. The installed build matches **489 of 489 words**. This is a guarded match. IDO produces 489 words with the original 328-byte frame, and 130 bound words already agree at their original offsets. The object builder applies 361 checked replacements, including two positions where a binding changes despite identical bound words.

## Caller and geometry

The exact 20-word dispatcher `func_15149490` reads the signed selector at record offset `0x12`. It skips -1. Entry 4 in `D_8008A670` points to the ribbon renderer at ROM offset `0x22F140`. The indirect call at `0x151494C0` passes the display list cursor, the record and the signed 16-bit view. The return value is the next cursor.

The alternate source suggested the broad structure. US loads, stores and calls establish the field sizes and argument order. The record carries a state block at offset `0x28`. An inactive actor or a mismatched identity byte retires the record by writing -1 to `unkE`. Missing matrices or a failed 448-byte allocation leave the cursor unchanged.

Two transforms produce the endpoints. The renderer crosses the segment direction with the camera-to-midpoint vector, then scales the result to 35 times the width. A zero cross product gives zero width. The six quads share edge positions. Sine modulation narrows the middle of the ribbon. It starts at zero below 20 units, increases linearly to 0.6 at 70 units and stays there. Each segment emits four white vertices and two triangle commands. The texture advances by 2,048 / 6 units per segment. The vertex flag halfwords stay untouched.

## Match evidence

- The normalization schedule reuses the raw arithmetic and memory operations. It removes two private spill pairs, a redundant cursor reload and a duplicate texture conversion. The original recomputes the Y and Z products on the second corner, carries the next phase separately, and has two more latency slots. Three private scalars move by four bytes. The branch distances change at words 195 and 469.
- Ten symbolic paths agreed on 1,754 events including call arguments, branch tests, nonstack stores and returns. The raw loads of `D_800A4AC8[6]` and `[7]` occur in reverse order. Both feed one OR with no intervening store or call. This analysis assumes disjoint live buffers, ordinary nonvolatile data and finite game coordinates.
- All 51 neighboring functions and 1,237 existing guard rows in the owner stayed fixed. The compact pool preserves its first 156 bytes. Seven HI/LO pairs bind to the original literal slots in relocation order. The new suffix uses the old alignment padding and includes an unused duplicate of 1/6. The installed object preserves the original pool and all 38 target bindings.
- Both object builders agreed. Fifteen GNU links across five layouts passed. Tests rejected all 361 stale expected values, 489 changed instructions, 836 incorrect bindings and 14 changed caller, table, pool or helper sites.
- Each of the original, raw and padded streams ran 544 profiles. All 1,632 executions agreed with the model. Each stream included 64 failed allocations, 256 executions of the linked length routine and 3,072 calls to the linked sine routine. Eight other helpers were modeled. All ten helper slots match across 611 words.
- The guest reached 487 words. Words 35 and 228 duplicate likely delay slots. The untaken paths branch past the duplicate instructions. All 43 removals of externally visible stores were detected. Original and padded states agreed across 3,774 interrupted executions.
- The SDK32 check ran the source directly and through the C dispatcher with controlled helpers. All 1,536 entries passed across O0, O2 and O3 with strict aliasing and UBSan traps. All 30 deliberate errors were detected. The test uses a scalar SSE square root and checks each sine argument against the seven expected phases.
- Production Make compiled one owner. The complete ELF agreed with the private Make, the independent original-slot link and the byte prediction. Of 1610 changed bytes, 1574 were in the function and 36 in symbol metadata. All 1,454 other objects, 5,947 other named functions, 189,088 protected bytes across 720 owners and all conversion rows stayed fixed.
- Seven focused tests passed in each tools setup. The shared check verified 11,277 existing file fingerprints and reused previous broad results. The isolated overlay preserved 358 changes in the sibling checkout. The scoped graph refresh retained prior IDs and verified the dispatcher and twelve calls.
- A sampled PC scene has an empty generated function. Its active build provenance remains unknown. No host files, Release artifacts or saves changed. Gameplay and hardware rendering remain untested.

## Checkpoint and next target

Local evidence is in `conker/build/game-next-function-151d014c-n415-private`.

Production ELF SHA-256 `25d948530b10d6b39a5ac9ec3475d06127c59381e667501821dec5f5090b093d`

Private evidence archive SHA-256 `5053ba507af8c2dfaf3b677e15adf0de2925eefcf79b0502a116e57788c54b67`

Total **5,015 / 5,527 (90.74%)**, Game **4,342 / 4,854 (89.45%)**, zero address drift and 512 still different. **236 more** exact functions reach 5,251 and the 95% goal.

Start with `func_151432BC` in `conker/src/game_16EE20.c`. Its 254-word slot has 230 differing words and an 80-byte frame. Its 12 calls use three exact providers. The three installed callers are `func_150EC520`, `func_151058B4` and `func_151A8F1C`. The fourth call at `0x151CE92C` exists only in the original. Compare the commented C with the assembly and check the five-argument interface at all four sites. See `dependency-callers.json`.

Then return to `func_151CE6D0`, the last zero-return stub in `generated_1FA770.c`. It has a 264-byte frame and 202 differences in 212 words. The exact 45-word dispatcher `func_15149264` selects it through `D_8008A4E8[33]` at `0x151492B0` using the signed byte at record offset `0x11`. Its signature is `void (*)(struct260 *)`. The pointer is at ROM offset `0x22F02C`. Of its five providers, only `func_151432BC` remains unmatched. Both targets and all previous private holds remain uncredited.
