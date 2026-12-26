# Texture list reset

## Game

`func_1519582C` (`resetTextureLists`) clears two list head and tail pairs and resets the generated asset ID to -2. Pairing the assignments lets IDO emit the original 15 words and ten relocation sites without the two volatile pointer locals or the eight guards from [Note 110](110-game-global-reset-order-match-20260926.md). The compiled MIPS store order is E4, E0, EC, E8 and F0. Native callers rely on the resulting values.

The startup caller `func_1500E470` now has an explicit void prototype for the reset. Its compact text, function metadata and relocations stayed identical.

## Verification

- The existing literal verifier accepted the original compact object against the previous manifest. Only the reset's first eight words changed. Its set of relocation targets and kinds stayed identical. The other 68 functions, all function boundaries and all relocations outside this reset stayed fixed. The updated owner manifest records the changed hashes and relocation positions. The literal verifier accepted the new compact object and the padded object was byte-identical.
- `scripts/verify-texture-list-reset.py` checks raw IDO output against the production slot and the linked Game code against retail. It traces the five stores in 64 direct MIPS calls and 64 calls through the startup JAL and delay slot. It also checks the adjacent bytes. Native SDK32 checks passed 64 cases each at -O0, -O2 and -O3. Only the call window was exercised in startup.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. Assembly inventory remains 132. The complete 67,108,864-byte US ROM reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,286 guarded functions use 92,714 rows.
