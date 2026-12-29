# Game sequence record maximum scan

[updateSequenceRecordMaximum](../../conker/src/game/generated_49D30.c#L286) clears the output, checks for an override and scans preferred records before trying fallback values. The fallback loop uses the record index directly for the 16-bit entry count. Its enable test and count use the same unsigned temporary. Keeping the preferred cursor setup on one line affects IDO scheduling. Four fewer guards remain overall, with 70 of 105 words matching directly.

## Verification

- Run `python3 scripts/verify-sequence-record-maximum.py` in the US build environment. The script checks 18 relocations, all guard rows, the linked and retail slot, and both calls and delay slots at 0x1501D9C4. The MIPS tests covered all 105 instructions in each of three versions across 436 cases. Six guest alias cases and 156 retail versus fitted fault prefixes passed.
- The private caller test exercised 216 three-way call sequences using the retail instructions. The following provider was modeled at the call interface. The private native 32-bit tests passed 218 cases each at O0 and O2 with UBSan and rejected all eight negative controls.
- Three compiler profiles preserved 56 neighboring functions. Sixteen independent GNU link rebases passed. All 1,475 fitted objects stayed unchanged and the independent ELF matched the production link.
- The recount confirmed 5,919 byte-exact functions with zero drift. The entire 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
