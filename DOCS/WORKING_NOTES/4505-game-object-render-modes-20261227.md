# Game object render modes

[writeCapturedObjectRenderModes](../../conker/src/game/generated_1E0560.c#L636) (func_151B4A14) now emits 85 of 89 words directly, up from 74 in [Note 1206](1206-game-owner-captured-object-metadata-adapter-byte-match-20261010.md). The 104-byte frame, both call relocations and all argument locations are unchanged.

The custom path captures the helper's opacity once after writing alpha. The three primary channels receive this intensity in blue, green, red order. This preserves the observed order when outputs share storage. The fallback still forwards all fourteen arguments and narrows the result to one unsigned byte.

## Remaining differences

Only the intensity load and three stores at word indices 46, 48, 50 and 52 use t8 instead of v0. All 89 manifest checks remain active to detect a change elsewhere in the register lifetime. Eleven former corrections now check unchanged instructions. The 85 unchanged words include the two relocated calls.

## Verification

- Run `python3 -B scripts/verify-object-render-modes.py` under WSL after building. It compares a fresh owner compile with every manifest entry, the production object, both call bindings, the ELF, the US image and the callback registration.
- Both private and installed runs passed 8,268 cases per stream across retail, raw and fitted MIPS. The tests covered all mode bytes, helper mutations, aliases, 166 fault prefixes and six negative controls.
- The private native 32-bit harness passed 8,192 full-memory and 4,096 alias cases at -O2. No gameplay or hardware test was run.
- The entire 17-function object stayed identical. Focused Make rebuilt the owner and fixed-span companion. All 1,475 object hashes, the ELF, map, binary and progress CSV stayed unchanged. Existing duplicate recipe warnings remain.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,489 guard rows remain across 1,012 Game, 57 Init and one Debugger function.
