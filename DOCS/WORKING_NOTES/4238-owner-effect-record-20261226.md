# Owner effect record

Game `createOwnerEffectRecord` (`func_15158BD0`) emits all 65 words and three relocations directly from C. The 23 scheduling and register guards from [Note 2081](2081-game-owner-effect-record-factory-guarded-match-20261104.md) are gone.

The owner identity is captured alongside its pointer. The enable byte is cleared after the position copy. Setting bit zero for nonzero input produces the retail OR instruction. The classifier still receives the new record and rejection releases it.

## Verification

- The production literal check initially rejected the new compact text. The before and after objects have identical extents and bindings for all 37 functions. Only the 23 previously guarded words changed. [Tools d6ffb55e](https://github.com/gipson-dev/64CBFD-Tools/commit/d6ffb55e7fe699f3d1815913a6e84994cdd7e896) pins the new text and function hashes alongside the earlier profile. Both accepted their original objects and rejected mutations to the factory, a neighbor, the pool and a relocation.
- `python3 -B scripts/verify-owner-effect-record.py` checks the 260 retail bytes at ROM 0x186080. The guest tests reached all 65 words across 192 cases per body, including missing owner, allocation failure, classification failure and success. Fault injection produced 122 observations at 33 distinct boundaries. The seven direct calls and their delay slots match the ROM. This is a static check of the call sites.
- Native 32-bit tests passed 4,096 cases per optimization level at -O0, -O2 and -O3. Fourteen negative controls failed as expected at -O2.
- The production rebuild preserved all 1,475 object hashes, ELF, map, binary and progress rows. The four existing pointer/integer warnings elsewhere in the file were unchanged. All 5,919 linked C functions match with zero drift. All 132 assembly slots remain. The independently reproduced 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,987 of 5,246 direct matches (76.00%). Overall, 4,589 of 5,919 match directly (77.53%). The 1,330 remaining guarded functions use 93,307 rows.
