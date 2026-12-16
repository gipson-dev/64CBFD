# 3146. Paired attachment constructor

On 2026-12-16, `func_150F9BB0` replaced the placeholder in `conker/src/game/generated_126F60.c`. The production recount reached **5,110 / 5,527 (92.46%)** overall and **4,437 / 4,854 (91.41%)** in Game. All 417 remaining differences are in Game. Address drift is zero. **141 more** matches reach 95%.

## Record and child setup

The original caller `func_15071830` passes the owner at `D_800D154C`, channel 255 and context 1. The constructor records the owner's identity before requesting a 70-tick record. Slot 77 selects the callback recovered in [Note 3145](3145-game-attachment-pairs-match-20261216.md). On success the constructor copies 24 bytes to record offset `0x28`, then makes two attempts per child type. Each attempt stores the returned pointer, including null. The primary children receive a random variant of 1 or 3 and a 92-byte state. The secondary children receive 24 bytes at offset `0x170`. Both final calls also run when the record allocation fails.

The settings start at stack offset `0xF8`. The first descriptor starts 92 bytes later at `0x154`. The helper `func_151407D0` copies 120 bytes. The C aggregate keeps the first 28 descriptor bytes inside that copy. Testing with patterned stack memory checks padding without assigning it a meaning.

## Matching evidence

- IDO emits 386 words and a 552-byte frame. 276 words match directly. The guard ledger accounts for 110 instruction changes and one high relocation at `+0x310` whose instruction bits already matched. An independent check permuted the instructions and exchanged the payload address and first-loop pointer registers, then compared every word and relocation with the assembly. No words were inserted or omitted.
- The 13 named constants keep the preceding data and the callback's scale binding intact. All 45 relocation sites were checked at five placements with ten GNU links. All 111 guards rejected a stale word and a wrong relocation. The other 17 functions in the object stayed fixed.
- The raw and padded routines each passed 65 direct cases and 17 through the original caller, using retail memcpy. Simulated providers checked arguments, descriptors, identity changes, all child availability masks and failed record allocation. The 32-bit native fixture passed 128 cases at each of `-O0` and `-O2`. The callback fixture now isolates the callback from the new constructor. Twelve guest mutations and a separate change to the scale constant were detected. A change to a reserved bit in the floating-point transfer was ignored by the interpreter.
- The isolated and installed suites each passed 320 tests. Both tools checks passed and 11,411 prior files were fingerprinted. The private and production builds agreed with the original-assembly link and independent full-image prediction. All 1565 changed bytes were accounted for, with 1317 in code and 248 in ELF metadata. The 1,454 other objects and 189,088 protected data bytes were unchanged.
- The sampled PC-port scene still has an empty constructor. No host gameplay was tested. Release files and saves were untouched.

The production ELF SHA-256 is `e6ec86995060772b22b20bb50638e77d87b35658319f7378084145cc8d258450`. The private archive SHA-256 is `9426db6d15ae670f20bae3f3bd3b69b0a6d625f121837de91e61e08fb2d0f9fd`.

## Next

Review the 328-word `func_150FA520` and its helper calls, random selection and payload copy. The other remaining difference in this owner is `func_150FAE18`.
