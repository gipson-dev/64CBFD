# Seven Game constant pools use object-level bindings - 2026-12-24

The Makefile now binds the compiler's read-only data section once per object through RETAIL_RODATA_SYMBOL. The special game_3BA70 recipe also passes that setting to the padder. The C sources and compiler flags are unchanged. The removed rows changed only the relocation symbol, with identical instruction words on both sides.

| Function | Retail pool | Removed | Remaining |
| --- | --- | ---: | ---: |
| func_1500E738 | jtbl_800961D0_game | 2 | 0 |
| func_1518B2A8 | D_800A73E0 | 10 | 0 |
| func_15036148 | D_80097D74 | 2 | 6 |
| func_1512B1B8 | D_800A3678 | 2 | 46 |
| func_150AE790 | D_8009F774 | 10 | 38 |
| func_15179008 | jtbl_800A71F0_game | 2 | 1 |
| func_1507C3E0 | jtbl_8009B4A0_game | 6 | 186 |

Two candidates remain unchanged. generated_1E73B0 has additional references mapped to D_800AA8A0. In game_36680, 12 of 16 raw jump destinations differ by four bytes after rebasing to the function entry.

## Verification

Run `python3 -B scripts/verify-pool-bindings.py` with the local US image, ELF and 32-bit toolchain.

- The verifier checks all compiler pool references, 143 relocated jump destinations and 12 float words against linked Game data. It compares the seven linked functions with retail and separately binds the two guard-free compiler outputs.
- View scaling passed 420 caller prefixes per stream and 2,048 native cases per optimization level. Five incorrect variants were rejected. The floor scatter oracle covered all 257 instructions. Its native wrapper passed 16 cases each at O0, O2 and O3 and detected a changed scale. Helpers were modeled. No gameplay or hardware test was run.
- The build forced the seven affected objects with eight compiler invocations including the separate reset profile. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,169 word guards across 1,685 functions and 4,230 guard-free functions (71.51% of 5,915).
