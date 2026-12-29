# Game accumulator descriptor stores

[emitAccumulatedBursts](../../conker/src/game/generated_188440.c#L136) (func_1515B21C) handles entry 12 of D_8008A4E8. The [original audit](2818-game-accumulator-burst-match-20261201.md) describes the accumulator, helper calls and workspace lifetime.

Moving the field0C clear before field04 rotates ten independent zero stores. No descriptor read or helper call intervenes. The compiler now emits the nine retail stores at +0xB0 through +0xD0. The guard at +0xAC checks the new field0C store and retains the earlier replacement. IDO emits 125 of 246 words with their original bindings directly. The remaining 121 rows comprise 119 word changes and two relocation-only changes.

## Verification

Run `python3 -B scripts/verify-accumulator-burst.py` from the repo root after a US build in WSL. The [regression test](../../scripts/verify-accumulator-burst.py) uses the Make compiler command and checks 606 cases against retail, raw and fitted code.

The private comparison included the prior raw object as a fourth stream. All 606 guest cases and 288 connected cases passed, including the dispatcher and original RNG helpers. The 32-bit native harness passed 606 cases per profile at -O0, -O2 and -O3 and rejected six mutations. These tests used the current inputs and the existing behavioral models independently of the archived experiment's preflight.

The tools checker pins the new body and complete text. The explicit historical manifest still verifies the prior build. All 11 neighbors, 35 function relocation sites, the 64-byte pool and 26 pool references stayed unchanged. Production checks rejected the old schedule, an altered store and a modified literal.

The independent fitted object and link reproduced the baseline. Production Make preserved 1,475 object hashes, the ELF with 20,292 symbols, map, binary and progress. All 5,919 linked functions matched with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
