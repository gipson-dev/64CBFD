# Descriptor height callback matches without guards - 2026-12-24

The callback in `generated_DC6B0.c` now takes the owner pointer passed by `func_1515F270`. It reads the signed lower height at descriptor offset 2 and adds the signed offset at 8 for the upper height. Repeating the lower field expression lets IDO reuse the load and emit the retail addition at +0x18. All 18 words now match after relocation, removing the guard from [Note 012](012-generated-near-match-normalization-20260925.md).

## Verification

Run `python3 -B scripts/verify-descriptor-heights.py` with the US inputs and SDK32 toolchain.

- The aligned ROM scan found no direct jump or call and one pointer at 0x22FB5C in D_8008B090 slot 3. The original dispatcher passed 588 cases across two stack alignments, signed boundaries, slot 3 and invalid selectors. The test exercises the original provider's null attachment path and models the provider separately to check outgoing arguments.
- The SDK32 harness passed 196,608 cases per profile at -O0, -O2 and -O3 with LTO. All signed halfwords were tested as the lower bound with three offsets. Two incorrect variants were rejected. Gameplay was not tested.
- Make rebuilt generated_DC6B0.c once. IDO reported the existing pointer conversion warnings in the unrelated func_150B02C0 callers on both the original and revised sources. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,225 word guards across 1,699 functions and 4,216 guard-free functions (71.28% of 5,915).
