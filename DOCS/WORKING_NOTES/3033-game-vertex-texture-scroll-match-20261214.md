# 3033. Circular texture offsets for two vertex runs

2026-12-14 · Game · `func_1510C8A8` · `conker/src/game/generated_138520.c`

## Recovery

The old zero-return placeholder skipped a frame update. The sole aligned direct call in the US image comes from `func_151749F8` at VA `0x15174A24` (ROM `0x1A1ED4`). The caller already declares `void func_1510C8A8(void)`. Its 43 linked instructions match the original caller. The updated slot occupies US ROM `[0x139D58, 0x139FC0)`.

The count at `D_800D9E64` controls a walk through the pointers at `D_800D9E60`. A nonzero mode skips the record. A primary coordinate array advances the 16-bit phase by the low half of the step times the frame delta. The function scales the phase by a full turn divided by 65,536, then multiplies sine and cosine by the radius. It truncates each product toward zero before narrowing to a signed halfword. Both runs write S and T from saved coordinates plus these offsets, so repeated updates do not accumulate rounding error in the vertices.

| Record offset | Meaning |
| --- | --- |
| `0x00`, `0x04` | Pointers to saved S/T pairs |
| `0x08`, `0x09` | Vertex counts |
| `0x0A`, `0x0B` | First vertex in each buffer |
| `0x0C`, `0x0D` | Mode and unused byte |
| `0x0E`, `0x10`, `0x12` | Unsigned phase, step and radius |

## Secondary-only case

The original loop loads T and S from `0x50(sp)` and `0x52(sp)` before processing the first record. A primary pointer initializes those offsets even if its count is zero. With only a secondary pointer and a positive secondary count, the first enabled record can read unwritten stack values. The matching C preserves the original loads under IDO. Reading those uninitialized locals has undefined behavior in portable C. A native port needs a defined policy if real data reaches this case.

To check reachability, the guest harness ran the original initializer `func_1500FF9C`, constructor `func_1510C4AC` and scanner `func_1510BF60` with synthetic display lists and bounded allocation and image loading. Both scans can succeed independently. Across 64 fixtures and 192 frame executions, the 16 secondary-only fixtures produced four different offset pairs from the seeded stack. This establishes the synthetic case only. Real level data, hardware and gameplay remain unverified. The scanner and constructor still have placeholders in this C file and receive no credit.

## Match and validation

- All 151 body instructions match directly after binding the 12 original references. The 104-byte frame and three trailing alignment words match. Declaring the signed offsets before the floating results preserved the original stack layout. The existing compiler profile and both padding paths agree. No target guards were added. All 84 existing owner guards and 13 neighboring functions stayed fixed.
- A target-specific Makefile entry binds the one local float pool to `D_800A2CC0` (bits `0x38C90FDB`). No second copy was linked. Fifteen GNU links checked five carry layouts. The negative controls distinguish each of the 12 bindings.
- The original, raw and padded streams agreed on 660 cases, including 330 through the frame caller, for 1,980 complete executions. Another 1,932 runs compared 644 memory-access cut points. The 145 visited instructions exclude six sign-correction instructions unreachable with zero-extended 16-bit inputs. The trigonometric providers were bounded. Secondary-only, overlapping memory and synthetic multi-record cases are guest evidence.
- The SDK32 harness exercised 554 defined input vectors, including 277 through the C frame caller, under `-O0`, `-O2` and `-O3` with strict aliasing and UBSan traps. The optimized builds used LTO. All 1,662 entries passed and all 18 negative controls failed as intended. This harness suppresses the possible-uninitialized warning for the documented guest-only path.
- The embedded and isolated sibling tools each passed seven focused tests from fresh compiler output. The pre-existing shared suite evidence was reused after fingerprint checks. Installed-image verification ran again in each environment.
- The independent image prediction, original-instruction substitution link, private Make and ordinary production Make agreed byte for byte. One production IDO invocation rebuilt the edited source. The Makefile retained its previous timestamp because the new binding applies only to this object. The other 1,454 objects, 5,947 other named functions, conversion rows and 189,088 protected bytes across 720 owners were unchanged. The ELF changed by 482 bytes, with 466 in code and 16 in metadata from two symbol permutations. No image ranges were excluded.
- A read-only check of the sampled `64CBFDOGL` scene output found an empty function. Its use in the active host build is unverified. The host project, Release build and saves were left alone.

## Checkpoint

The local evidence directory is `conker/build/game-next-function-1510c8a8-n393-private`. The replay uses `tools.tests.test_game_vertex_scroll_1510c8a8_match` with private inputs and a fresh `CBFD_VERTEX_SCROLL_1510C8A8_OUT` under the consumer build directory.

- Production ELF SHA-256 `aac674ce55dc2b0242b5d448581c096fe7d4e8e174c80808deb9e1386f913a90`
- Read-back private bank SHA-256 `0c32066e3fa5c90e8df8853f6682ac2d6f5d9c8b0cfa559614abcddb7f8e6da7`

Total **4,993 / 5,527 (90.34%)**. Game **4,320 / 4,854 (89.00%)**. Init 492/492 and Debugger 181/181. Zero address drift and 534 still different. At this denominator, **258 more** matches reach 95%. Check `func_15150F90` in `generated_17CAF0.c` next. Its zero-return placeholder conflicts with a typed void declaration in `generated_173D40.c`.
