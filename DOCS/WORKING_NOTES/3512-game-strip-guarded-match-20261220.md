# View-facing strip renderer in production

`func_1513FAB4` builds four vertices from the scaled endpoints, view direction and strip width. It returns the first vertex or NULL. The two unit-scale wrappers and the forwarding wrapper `func_151B863C` now return that pointer explicitly. The forwarding object stayed byte-identical.

## Compiler comparison

The raw IDO function matches the 336-word length, 152-byte frame, five call relocations, eight branch positions and targets, and the six cursor writes described in [Note 3511](3511-game-strip-cursor-sequence-20261220.md). It matches 116 words directly. The other 220 words use expected-word guards for register allocation, instruction ordering and cursor reuse. In the alternate path IDO reloads the cursor from stack offset 148 twice where retail reuses the value and emits two additional nops. No relocation is patched. A natural compiler match remains open.

## Verification

The seven tests in `tools.tests.test_game_oriented_strip_1513fab4_study` cover the raw owner, 587 paired model cases, 503 native cases per executable, cursor traces, 126 caller executions and the exact guard ledger and linked bytes. They do not establish arbitrary private stack alias behavior, indirect renderer dispatch or on-screen appearance.

The independent prediction, isolated Make and production ELF agree at SHA-256 `ef6371477984b3d9cd6d807aeb5dd0d537f4f079c2458034c4c2a94b5b5dcb96`. All 58 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port change was required for this N64 build.
