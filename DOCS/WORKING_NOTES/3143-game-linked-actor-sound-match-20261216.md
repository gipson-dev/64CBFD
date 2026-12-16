# 3143. Linked actor intensity and sound

On 2026-12-16, `func_150F4A38` in `generated_121A20.c` replaced a zero-return placeholder. All 177 retail words at ROM `0x121EE8..0x1221AC` compile directly from C. The production recount reached **5,107 / 5,527 (92.40%)** overall and **4,434 / 4,854 (91.35%)** in Game. There is no address drift. Another 144 matches reach 5,251.

## Registration and behavior

`func_151321D0` reads actor byte `0x72` and calls through `D_80089914` at `0x151322A0`. Slot 7 contains this callback at `0x80089930`. It accepts a byte pointer and returns 1, keeping the actor active at this check.

The first two flags of the motion payload at actor offset `0x194` control distance work. Bit 0 sets intensity to zero below 500 and 255 from 1200 onward. Between those thresholds, the code multiplies the single-precision difference by two double constants in order and truncates the result. Bit 1 permits sound updates unless bit 2 is set. An existing sound follows the actor. A new sound starts only below 200. The random draw precedes the sound ID read, and the returned handle is combined with a fresh read of the packed word.

## Evidence

- Declaring the delta vector in the distance block after the origin pointer restored the retail 96-byte frame and vector offset. GCC gets an initial distance of zero to avoid a possible-uninitialized diagnostic on the inactive path. IDO retains the original branch structure. No guard ledger or Makefile edits were needed.
- All nine relocations matched across five link layouts. The other five functions in the same object retained their bodies and bindings. The private and production builds agreed with the independent original-assembly link and complete image prediction. All 1,454 other objects were identical. Of 568 changed bytes, 511 belong to the callback and 57 to ELF metadata. All 189,088 protected bytes passed.
- The raw and padded guest runs each passed 192 direct cases and 48 through the real dispatcher. The tests execute the original listener lookup and distance routine with simulated sound and random services. They cover threshold equality, flag combinations, negative coordinates, high handles and reads after service calls. Seven instruction changes and eight image changes were detected. The 32-bit native tests passed at both optimization levels.
- The isolated and installed suites each passed 311 tests. Both tools checks passed and 11,409 prior files were rechecked. The sampled PC-port scene contains a stub. No host release, saves or runtime playback were tested or changed.

The production ELF SHA-256 is `28f7e69e417a6b694f994afd7056fffb254c8e234f39c3011b95c729aea06ab8`. The private evidence archive SHA-256 is `91c25202a91d00bb1ebd8b91263463ef0b32ce32486067614aa9bfaa28006b23`.

## Next

`func_150F4DEC` is the last differing slot in this file. Check its selector callback, paired endpoint generation, resource selection and ten-argument call to `func_150F4570`.
