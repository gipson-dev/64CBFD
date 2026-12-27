# Game quad ground contact

`placeQuadAtGroundContact` (`func_15172B20`, generated_19F150.c) now emits all 74 words and eight relocation sites directly under IDO. This supersedes the eleven guards in Note 2294. The two trailing padding words remain separate.

The signed radius converts once to a floating distance. Declaring the sine and cosine before that distance puts the saved cosine at sp+0x50 and radians at sp+0x3C. The surface, height and hit outputs now occupy sp+0x48, sp+0x44 and sp+0x40. Separate returns for a missing hit and the invalid height restore the two exit branches and their delay slots. The successful path forwards the original angle.

## Verification

- Run `python3 -B scripts/verify-quad-ground-contact.py` after building. It compiles the installed source into temporary storage and compares both the raw object slot and its bound bytes to production and retail. The historical harness reports source_installed=False for its temporary object.
- All 432 guest cases and 432 caller-window cases passed. Execution visited 73 words and literal comparison covers all 74. The caller check covers argument preparation in func_15171D4C. Helpers are modeled.
- A private copy of the Note 2294 native test with updated mutation patterns passed 432 cases and rejected five mutations at each of -O0, -O2 and -O3 under UBSan.
- The complete seven-function object was identical. Focused Make preserved 1,475 object hashes, ELF, map, binary and progress CSV. Duplicate recipe warnings remain. No gameplay test was run.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,468 guard rows remain across 1,010 Game, 57 Init and one Debugger function.
