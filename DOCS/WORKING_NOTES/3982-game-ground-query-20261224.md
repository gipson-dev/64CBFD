# Ground and ceiling queries - 2026-12-24

Converted `func_1510E950` in `conker/src/game/generated_13BB20.c`. The three direct calls at 0x1510E814, 0x1510E8A4 and 0x1510E938 come from func_1510E7A4, func_1510E82C and func_1510E8BC. All omit the secondary vertex buffer. The first forwards the requested bounds. The others supply the default bounds and the third forwards the fallback switch. No aligned Game data reference enters the body.

The query filters four collision layers, checks triangle winding, and tracks the selected floor separately from the lowest eligible ceiling. Layer two may reuse the hit buffer for a second result, so the selected triangle and vertex base survive independently. Group and moving-platform identifiers use zero for no contact. Keep the retail floating sentinel comparison and the early exit for actors excluding layer three.

## Verification

- Run `python3 -B scripts/verify-1510e950-ground.py` with IDO and Unicorn. The 2,048 unguarded comparisons include 512 direct and 512 per wrapper. The test runs the retail winding helper with synthetic collision lists, checks calls and memory, and requires coverage of empty results, ceilings, both vertex outputs and both contact types. Gameplay remains untested.
- Private 32-bit native cases passed at -O0 and -O2. Changing either the group mask or the third vertex component failed at both levels.
- IDO emitted 833 words with a 328-byte frame. All 11 calls and the multiset of 111 relocations agree. The 450 guard rows adjust register allocation, spills and scheduling, including 14 omissions and 11 insertions for the 830-word slot. This is a guarded match. Revisit argument homes and the secondary scan before reducing guards.
- Production Make rebuilt one owner. All 1,475 object hashes, ELF, map, binary and 189,088 protected data bytes were unchanged. All 5,912 converted functions match after linking. The guard table contains 96,962 rows and 4,111 C functions remain guard-free.
- The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The audit covers all 541 original slots. The remaining 139 assembly routines occupy 82,808 bytes.

Three Game frames remain for ABI review. Check func_151D3480 next, including the interior targets referenced from 0x800AB170. No host-port changes.
