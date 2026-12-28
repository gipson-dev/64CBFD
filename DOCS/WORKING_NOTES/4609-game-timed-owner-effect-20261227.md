# Game timed owner effect guard reduction

[updateTimedOwnerEffect](../../conker/src/game/generated_EB340.c#L55) (func_150BDF0C) names the random samples used for the shade byte and the next timer interval. Their declarations place the configuration at SP + 0x94 and the payload at SP + 0x38 in the retail 0xF0 frame. Both objects remain 88 bytes. The draw order and unsigned modulo operations are unchanged.

Seven of 42 guards remain. IDO folds the owner address into two loads and the timer store. Retail computes the context pointer separately, saves it and reloads it. The ledger still inserts those three words and adjusts the three accesses and the initial branch. Raw C emits 142 words for the 145-word slot. No compiler-only credit was added.

## Verification

[verify-timed-owner-effect.py](../../scripts/verify-timed-owner-effect.py) checks a fresh compile, the seven edits, fitted object, linked ELF and US image. It extracts current providers and the 98-entry callback table, checks index 79 and exercises the actual parent dispatch. The existing test module also imports the local n315 baseline for symbols.

- Raw and retail each passed 680 root cases and 300 parent cases against the defined-state model. This checks emitted fields, random draws and calls. Unspecified payload bytes and private stack contents are outside that equivalence.
- Native SDK32 passed 860 cases each at -O0, -O2 and -O3 using separate translation units, strict aliasing and LTO. No live gameplay was tested.
- The other seven raw functions in the owner stayed unchanged. All 1,475 object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,652 guard rows remain across 929 Game, 56 Init and one Debugger function.
