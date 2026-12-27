# Game record color fade

[updateRecordColorFade](../../conker/src/game/generated_19A8B0.c#L910) (`func_1516FBCC`) now emits all 97 words and six relocation sites directly. This retires the 84 guards from [Note 1411](1411-record-color-fade-proven-normalization-and-match-20261015.md). The frameless callback remains in slot 4 of the record dispatcher.

Naming both unsigned color endpoints as full words and reusing the phase local after storing its capped value restores the register allocation. The completion check still uses the full fade value. The repeated width test is intentional. A negative height alone does not complete the effect.

The IDO branch relies on the observed MIPS SLLV instruction for counts above 31. Such shifts are undefined in ISO C. The portable branch explicitly masks the shift count with 31, following the selector precedent in generated_185560.c. The verifier checks the actual IDO output and exercises every byte count in the guest.

## Verification

- Run `python3 -B scripts/verify-record-color-fade.py` after building. It checks the fresh IDO body and relocation bindings against production, the bound bytes against the ELF and US reference at ROM offset 0x19D07C, and the dispatch entry at 0x231670.
- Private and installed runs each compared 3,586 guest cases covering all 96 reachable instructions. The dead load at 0x1516FCC0 was checked statically. All 194 fault prefixes and 20 bounded aliases agreed. The 256 dispatcher cases included 160 cleanups and exercised both destructor routes. Lower unlink and destructor behavior stays modeled.
- The portable 32-bit build passed 131,074 cases each at -O0 and -O2 with UBSan. All eight negative controls failed as intended. No hardware or gameplay test was run.
- Focused Make preserved the complete 30-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,982 guard rows remain across 1,002 Game, 57 Init and one Debugger function.
