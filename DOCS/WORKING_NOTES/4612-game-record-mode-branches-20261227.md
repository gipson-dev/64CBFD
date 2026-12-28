# Game record mode branch recovery - 2026-12-27

In conker/src/game/generated_14CE30.c, func_1511F990 (registerAndPropagateRecordMode) retains its record pointer and action ABI. The retail image has calls at ROM offsets 0x145E74, 0x1463E8 and 0x148608.

## Branch audit

For a new record matching the scene, action 3 promotes modes 0/1 to 3 when unshared and demotes 2/3 to 1 when shared. Otherwise the mode stays unchanged. The apparent inversion at +0x13C reflects the order of both arms. For other scenes in the action 0/2/3 block, only action 3 without sharing selects 3. Expressing both tests in retail order removes guards at +0x130, +0x13C and +0x19C. Seven other changed instructions retain the same retail targets and now use the retail branch or assignment order with different registers. All raw relocations stayed unchanged. 77 of 162 words now match directly, with 85 guards remaining.

The Init formatter func_100020D0 at +0x32C and +0x528 also reverses assignment order. Both loops require positive padding before taking the smaller of the remaining count and 32, so the signed and unsigned comparisons agree there. This local inspection found no additional logic error. It does not qualify the whole formatter.

## Validation

- Replayed the tools/tests/game_record_mode_registry_1511f990_models.py and native.py suites with current ELF bindings, retail body and fresh raw object. All 2,873 guest cases passed including 24 overlap cases and coverage of all 162 words. Access traces differed in 681 cases. No fault-order equivalence is claimed.
- All 2,849 defined native cases passed both routes at -O0, -O2, -O3 and LTO. Six negative controls detected incorrect output. No gameplay test was run.
- The reset neighbor and fitted object stayed identical. Focused Make preserved 1,475 object hashes, the ELF and 20,292 symbols, map, binary and progress. The existing duplicate Make recipe warning remains.
- 5,919 of 5,919 linked C functions match without drift, with 132 retained assembly entries. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
