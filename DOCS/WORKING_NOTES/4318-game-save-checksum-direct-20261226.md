# Save checksum submission directly from C

[Note 1872](1872-save-checksum-submission-match-20261030.md) recovered `func_15007360` (`updateAndSubmitSaveChecksum`). Keeping the second seed update and the single-statement loop on one source line lets IDO schedule the unrolled checksum and address load in retail order. Splitting the loop body onto another line changed six instructions in the test compile. The checksum still covers bytes 4 through 103 and the submission gate still controls the 112-byte request at address 0x44.

All 56 words match after linking without nine former guards. The 17 neighboring raw bodies stayed fixed. Only .text and .rel.text changed in the fitted object. The HI16 and LO16 at +0x2C and +0x30 now use D_800BE2F0 with a +4 addend instead of D_800BE2F4. The only changed text byte is +0x33. Production matched the independently padded object exactly. The other 1,474 object hashes, ELF, map, binary and progress CSV stayed fixed.

Run `python3 -B scripts/verify-game-save-checksum.py` in WSL. The original assembly, IDO and fitted code passed 1,686 guest cases covering all words, 213 access prefixes and 51 cases across three alternate GNU link layouts. The current caller window at 0x1501C6C4 passed 36 cases. Native SDK32 passed 524,288 cases per profile at -O0, -O2 and -O3 with UBSan, including every seed pair and ten negative controls. The submission helper is modeled. No live saves, hardware or gameplay were exercised.

Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,484 guard rows remain across 1,215 functions, including 1,154 Game, 59 Init and two Debugger routines.
