# Packed motion callback matches directly in C - 2026-12-24

The packed motion callback `func_1516A648` now matches all 73 words after seven normal relocations. Masking the low byte in `record[0x2D] = level & 0xFF` leaves the full signed level available for the contact comparison. IDO now uses the retail temporary registers, eliminating the six corrections in [Note 2259](2259-game-packed-motion-update-guarded-match-20261111.md).

## Verification

- Run `python3 -B scripts/verify-packed-motion.py`. Raw IDO output and one alignment word match the linked ELF and retail image. The verifier checks dispatch index 7 and the protected Game data.
- The 8,192 modeled guest cases visited 72 instructions. The remaining load at 0x1516A6DC is skipped from the normal entry. The two active branches load velocity in their delay slots and jump to 0x1516A6E0. Completion jumps to the epilogue.
- Another 2,250 cases ran the linked position updater, damping wrapper and both velocity scalers with a simulated height result. Three 32-bit native profiles (-O0, -O2, -O3) each passed 768 cases and rejected ten incorrect variants with UBSan traps enabled.
- Other private probes were excluded. Reordering radial packet stores changed constant allocation. A test for `func_151B1AB0` matched only by reading a volatile parameter through a nonvolatile lvalue, which would introduce undefined behavior. Leave the analogous `func_15192920` unchanged as well.
- The private padded object matched production. Make rebuilt the affected unit. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,440 word guards across 1,750 functions and 4,165 guard-free functions (70.41% of 5,915).
