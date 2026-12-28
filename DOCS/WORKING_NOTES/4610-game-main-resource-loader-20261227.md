# Game main resource loader guard reduction

[loadMainResource](../../conker/src/game/generated_6A3D0.c#L50) (func_1503CF20) now indexes the typed resource tables directly. Each relocation loop reads its display list through the current table entry after the relocation call. The cleanup slot pointer is local to the failure path because earlier callbacks can replace later entries.

This eliminates fourteen stack corrections across two saved pointers. Eight of 22 guards remain. Two adjust the early request failure return and six adjust cleanup argument registers. Raw and fitted code both contain 274 words, 47 relocation sites and a 0x78 frame. The function remains guarded.

## Verification

[verify-main-resource-loader.py](../../scripts/verify-main-resource-loader.py) checks a fresh IDO compile, the remaining difference locations, fitted and linked code, and the calls at US image offsets 0x5B0BC and 0x6AFA4.

- Raw and retail passed 1,021 reference cases and 30 additional cases covering live table changes, cleanup callbacks and argument paths. The reference suite visited 273 of 274 retail instructions. Address 0x1503CF68 was unreachable.
- The 32-bit native harness passed 6,048 cases each at -O0, -O2 and -O3 with strict aliasing disabled. Removing the main allocation free failed the control. Services were modeled and live gameplay was outside the tests.
- The other fourteen functions in the compile with loop unrolling disabled stayed unchanged. The actual fit included the separately compiled func_1503D804. All 1,475 object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,638 guard rows remain across 929 Game, 56 Init and one Debugger function.
