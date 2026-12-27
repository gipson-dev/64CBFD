# Menu settings validator

The [validator](../../conker/src/game/generated_20AE20.c#L147) validateMenuSettings (func_151DD9E4) now emits 108 retail words and 38 relocations directly. This supersedes the return type inferred in notes 2390 and 2392. We removed the omission at +0x1A8. The existing relocation ordering rule remains in use.

## Caller evidence

The US image has two direct calls at 0x1500752C and 0x151E23EC. The first calls func_151E7EF8 immediately afterwards. The second returns through loadSelectedChapterSettings (func_151E22BC), whose only direct caller func_151E0424 continues chapter navigation without using the result. Neither entry address appears as an aligned pointer or direct tail jump in the decompressed image. Both functions now use void. Retail still leaves 23 in v0 after the final iteration. The chapter loader retains its separate scheduling guards.

## Verification

Run PYTHONPATH=. python3 -B scripts/verify-game-settings-validator.py from the repository root in the configured WSL environment with tools commit 6843319e.

- Four link layouts passed, including signed low-half carries. Four MIPS streams agreed on the resulting bytes and v0 in 11,776 cases. Both caller windows passed 512 cases combined and 389 fault prefixes matched.
- The native UBSan harness passed 11,776 cases each at -O0, -O2 and -O3. Five mutations failed as expected. The historical integer fixture passed separately with its additional return-value control.
- A private link and a production rebuild of both source units preserved the ELF. All 1,475 object hashes, the map, decompressed image and progress CSV stayed identical. Existing Make recipe warnings remain.
- All 5,919 linked C functions match with zero address drift. All 132 assembly slots remain. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware testing ran.

The remaining 88,889 guard rows cover 1,055 Game, 57 Init and one Debugger function.
