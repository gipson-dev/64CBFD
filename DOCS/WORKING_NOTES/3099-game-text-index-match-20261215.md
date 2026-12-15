# 3099. Text resource indices

2026-12-15 · N461 · `func_151E6964` · `conker/src/game/generated_20AE20.c`

The zero-return stub now rebuilds two pointer tables over packed strings. All **166 words** compile directly from C. The 664-byte function matches the US ROM from `0x213E14` through `0x2140AB`, with no new word guards, padding or alignment changes.

## Interface and behavior

`void func_151E6964(s32 selection)` receives 2, 4 or 1 in the delay slots of the three calls from `func_151E51EC` at `0x151E5264`, `0x151E527C` and `0x151E528C`. The caller ignores the return register. The routine compares signed group byte `D_800E0BEA` with the cached unsigned byte `D_800BEAAB`. A group change resets the cached selection before the equality check. The selection at `D_800E0BD3` is signed, as shown by both original byte loads.

If the selection changes and a primary buffer exists, the routine releases that buffer and clears its address. Only that path checks for a secondary buffer. When present it releases the secondary buffer, secondary index and primary index in order, then clears the secondary buffer address. The index fields themselves keep their old values until replaced. A selection with a zero low byte skips loading.

The primary load uses resource 28, the cached group and the original selection minus one. The first pass counts strings and reserves one spare pointer. The second pass writes their starting addresses. Selection 1 also loads resource index 2 and fills exactly 80 more pointers. Both scans advance past runs of NULs until they see a nonzero byte. The guest tests remove the final sentinel in each fixture separately and verify the exact address read. This models the original input assumption. It provides no bounds guarantee for malformed data.

## Evidence

- The existing IDO `-O2 -g3 -mips2` recipe produced the original 64-byte frame. Keeping `selection - 1` at the call site avoided an extra local and recovered the saved index location. All 46 relocations bind correctly. Fifteen GNU links across five placements agreed for the raw object, padded object and independent layout reference.
- The three incoming calls and eight outgoing calls match their original sites. The three callees are `func_10004074`, `func_1502B5C8` and `allocate_memory`. All 59 neighboring functions and the shared constant pools were unchanged in both object forms.
- `tools/tests/test_game_text_index.py` compares MIPS execution and native 32-bit C with an independent oracle across 504 cases each. It checks signed bytes, group invalidation, releases, load arguments, allocation sizes, index contents and the unused spare pointer. The isolated and installed runs each passed 122 focused tests and rejected 12 deliberate errors. Both project tools checks passed and 11,368 prior file fingerprints were verified. The standalone tools checkout retained its local changes.
- Ordinary production Make compiled one source with no forced targets. A second dry run required no compilations. The full ELF agreed with private Make and an independent prediction, including all 536 changed bytes. Of those, 508 are code and 28 are metadata (13 symbol-table bytes and 15 string-table bytes, including a four-symbol permutation). The file size stayed fixed. All 1,454 other objects, 5,947 other named functions, 189,088 protected bytes in 720 owners, conversion rows and 57,548 existing guard rows stayed fixed.
- The scoped Graphify refresh covers the C owner and new test. It retains 110,464 prior IDs and all 33 interior annotations. The sampled PC recompilation source has empty bodies for this routine, its caller and all three helpers. Active PC build provenance remains unverified. Host source, Release output and saves were untouched. These checks cover the N64 build and synthetic inputs only.

## Progress and next target

The production recount gives **5,061 / 5,527 (91.57%)** overall and **4,388 / 4,854 (90.40%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. With zero address drift and 466 differences, **190** more matches reach 5,251.

Next inspect `func_151EEBE8` in `generated_215960.c`. Its stub differs in 257 of 258 words. The call at `0x151EC624` comes from the exact `func_151EC3E8`. Of nine outgoing call sites, eight lead to exact functions. Check the remaining dependency on `func_151ED430` separately. Neither receives new credit here.

| Local artifact | SHA-256 |
| --- | --- |
| Production ELF | `4ee0f35e86e27c707fc772ec2848eb7addba31cde8e69d5edac9b3dbd861fea6` |
| Private evidence archive | `1747a79305fd2cbaf9304d09281b77d862e9450d73f788a1fb6f0c053d813cf6` |
