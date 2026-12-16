# 3126. Script ground effect at `func_150E4928`

December 16, 2026 · US Game · N490

## What command 9 does

The only direct call is at `0x1509EBAC` in [the script update handler](3125-game-script-record-update-match-20261216.md). The delay slot passes the record. The caller returns zero independently of this function, whose interface is `void func_150E4928(u8 *record)`. Correcting the caller declaration and test double left the caller object byte-identical.

The recovered function computes a signed slot by dividing the record displacement by 160, then checks the quotient against the live record count and zero. The division truncates toward zero. With a nonzero radius it makes two signed remainder draws per position. At the first position with hits, it scans backward and accepts strictly greater fixed-point heights, so the last list entry wins a tie. Five misses end the search. A hit selects the record surface or indexes the override table using 12-byte triangle records. The active vertex buffer supplies three positions. The function transforms them into 16-byte slots, writes only XYZ and passes a pointer array, mode 1 and a final zero to `func_150E4550`.

The US routine loads a previous stack word at incoming SP minus 32. If no hit exceeds `-0x800000`, that word survives and the float remains -10000. The IDO build retains this guest behavior. GNU C starts with a null pointer and returns before indexing an override through a missing triangle. Without an override it can submit a null packet. This native policy does not reproduce arbitrary incoming guest stack contents.

## How the match was verified

- The implementation shares [the scatter translation unit](../../conker/src/game/translation_units/111670_ground_scatter.c) and the recovered mixed argument declaration. The original owner retains the separate emitter placeholder. The existing scatter function and seven other neighbors retained their bytes and relocations.
- IDO 5.3 emitted all 229 words, 176 directly equal. The 53 expected-word checks account for the eight-byte frame difference (296 to 288), local offsets relative to incoming SP, register assignments and the independent height-floor setup and load order. No words were inserted or removed. All 21 relocations remain in place. All 106 corrupt word or relocation trials failed as expected.
- Independent assembly and the padded object had identical function payloads and bindings. Five link placements covered low-half carry. Retail and raw guest code each passed 480 cases plus two zero-width trap cases. Ten instruction mutations failed. Native 32-bit C passed 97 cases at each of `-O0` and `-O2` with undefined-behavior checks. Tests use controlled helper returns. The emitter itself remains unverified.
- The isolated and installed suites each passed 226 tests. Both project tools checks passed. The shared check fingerprinted 11,395 unchanged helper and fixture files. The separate tools working tree was preserved.
- Normal Make compiled three inputs. All 1,454 other objects and 5,947 other named functions were unchanged. The full ELF prediction matched with no exclusions. Of 721 changed bytes, 695 were in the target and 26 were symbol and string metadata. All 189,088 protected bytes across 720 owners matched. The next dry run scheduled no compiler work.
- Final ELF SHA-256 is `7370b923e3bf052df39448b404bd8bf3a8a6a671a72a56bb02de63b8a1fb7ac0`. Private qualification archive SHA-256 is `c51305ef144c8814f7305e62dbe08ddf82f90ee99d9c339f30cdae057ec324e2`.

## Checkpoint and next work

The installed recount is **5,090 / 5,527 (92.09%)** overall and **4,417 / 4,854 (91.00%)** in Game. Init and Debugger remain 492/492 and 181/181. There are 437 differences and zero address drift. Reaching 5,251 exact functions requires 161 more matches.

Five of the nine slots in `generated_111670` now match. Next inspect the 246-word `func_150E4550`. Verify the two exact callers `func_150E42F8` and `func_150E4928`, then compare the retail call from unmatched `func_150E1D14`. Check the mode flag before interpreting a triangle as offsets or a transformed pointer array. Keep `func_1508F9F4` on hold pending the stack provenance described in Note 3123.

The sampled PC-port drawroot output still has empty bodies for the new function and emitter. Its active build provenance is unconfirmed. No PC-port source, frozen Release or saves changed. This checkpoint makes no gameplay claim.
