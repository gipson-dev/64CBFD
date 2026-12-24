# Record state and group dispatch match directly in C - 2026-12-24

Both functions load unsigned fields into full-width integer locals. The memory layouts and input ranges stay unchanged.

- Script command 28 in D_800863FC selects `func_15155F3C` at ROM 0x22AF2C. The named state byte at offset 0x11 follows the key. The first matching record transitions from 2 to 0 or 3 to 2. A miss leaves both lists untouched. All 21 instructions now match without the three register corrections.
- The direct call at ROM 0x46648 passes 1 to `func_15113E54`. The dispatcher splits an unsigned halfword into a four-bit tag and a twelve-bit object index. Storing the key in an s32 preserves the range 0 through 65535 and removes 17 register corrections across 127 instructions.

## Verification

- Run `python3 -B scripts/verify-record-and-group.py` with Unicorn installed. The verifier compares 148 raw instructions after relocation with both the linked ELF and the reference image.
- 1,024 guest cases connect the state command to the original 21-word lookup across both lists, including duplicates and misses. Another 256 guest cases check callback order, disabled records, saved fields and boundary indices.
- At each of -O0, -O2 and -O3 the 32-bit native harness checked 512 state cases and all 65,536 packed member keys. It rejected both a changed state transition and a shortened index mask. Native lookup and external callbacks are modeled. No gameplay claim is made.
- Both private padded objects matched production. Make recompiled both owners. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,518 word guards across 1,760 functions and 4,155 guard-free functions (70.25% of 5,915).
