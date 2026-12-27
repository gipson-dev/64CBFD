# Actor selector mask

matchesActorSelectorMask (func_1515942C) now emits all 90 words, its 64-byte frame and the lookup relocation directly. [Note 2478](2478-game-selector-mask-defined-shifts-and-guarded-match-20261115.md) documented the 62 former guards, including ten omissions.

The five requested fields still accept -1 as a wildcard. The combined data mask starts with the second field and ends with the first. This expression lets IDO reproduce the retail byte loads and register assignments. MIPS SLLV uses five count bits. Portable C explicitly masks the unsigned count, including negative arguments and byte values above 31.

The [tools layout check](https://github.com/gipson-dev/64CBFD-Tools/commit/562fd08b973578c41a84ff73eee5420b5ff8870b) pins the shorter selector and complete compact text. Subsequent compact functions and references move back 40 bytes. All 36 neighbor bodies and their relative bindings were unchanged, with 262 relocation sites overall including 22 literal references. The previous layout still passed. Mutations of the selector, a neighbor, a literal and a relocation were rejected.

## Verification

Run `python3 -B scripts/verify-selector-mask.py` under WSL. The [verifier](../../scripts/verify-selector-mask.py) checks fresh compiler output, retail bytes and the linked function, caller window and lookup.

- 4,128 guest scenarios visited all 90 words. Another 512 cases used the seven-word caller window at 0x1507F128 and the 23-word lookup. Public access order agreed throughout the caller comparisons.
- Each of six SDK32 profiles ran 328,960 cases across signed selector and byte field values. Both narrower-mask controls failed as expected.
- The private 37-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe and unrelated pointer conversion warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,930 guard rows cover 1,072 Game, 57 Init and one Debugger function.
