# Mode-8 camera heading uses its original constant pool - 2026-12-24

The mode-8 update `func_15121C80` uses 999.0f to indicate that no one-shot heading override is pending. Both the comparison and the reset now use `NO_HEADING_OVERRIDE`.

The two former word guards changed only the relocation target at offsets 0x298 and 0x29C. The entire read-only pool for this object contains a single 999.0f followed by 12 zero alignment bytes. The existing Make setting `RETAIL_RODATA_SYMBOL` links that pool at D_800A3448. No instruction or addend is rewritten. The build verifier rejects changes to the constant, padding, references or addends.

## Verification

- Run `python3 -B scripts/verify-mode8-heading.py` after linking. The raw IDO object resolves to all 273 retail instructions and three alignment words. The 80-byte frame and caller at ROM 0x15590C match. A deliberately changed sentinel was rejected.
- The guest test from Note 3388 checked 512 fixtures, including turn parameters, override consumption and both position histories. Native 32-bit UBSan builds passed the same 512 input combinations at -O0, -O2 and -O3. Helpers were modeled. No gameplay or PC-port behavior was tested.
- The private padded object matched production. Make recompiled the camera owner and ran the pool verifier. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,516 word guards across 1,759 functions and 4,156 guard-free functions (70.26% of 5,915).
