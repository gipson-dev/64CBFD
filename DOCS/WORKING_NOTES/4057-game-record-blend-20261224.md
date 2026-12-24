# Record-based vertex colour dispatch matches without guards - 2026-12-24

[Note 419](419-game-record-mediated-dispatch-match-20260928.md) recovered the record lookup and five-argument blend call in `func_15173C90`. Assigning the masked halfword to a local flags variable lets IDO move the first argument before storing the fifth at +0x44 and +0x48. The three full-width parameters now describe the weight, selector and record ID. Only the lookup argument narrows to a byte.

## Verification

Run `python3 -B scripts/verify-record-blend.py` with the local ROM, ELF and 32-bit toolchain. All 27 relocated instructions match the linked and retail slots. The final zero word is alignment.

- The guest tests covered every instruction across 128 cases. Both retail call sites at 0x1509EC1C and 0x15118F08 resumed after null and successful lookups. The lookup and blend services were modeled, including replacement of the record table during lookup.
- Native checks ran 2,816 cases per profile at O0, O2 and O3. Three negative controls detected a missing flag mask, a changed record stride and swapped blend arguments. These checks do not cover gameplay.
- An independent screen for func_150A29C8 retained both alias guards. Split-word and union variants increased owner size, and [Note 2175](2175-game-record-occupancy-query-match-20261108.md) documents the signed LO16 carry needed for the low word.
- Make rebuilt generated_1A0E60.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,213 word guards across 1,692 functions and 4,223 guard-free functions (71.39% of 5,915).
