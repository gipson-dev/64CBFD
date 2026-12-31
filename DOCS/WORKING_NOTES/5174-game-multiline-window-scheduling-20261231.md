# Multiline window scheduling - 2026-12-31

[drawMultilineWindowText](../../conker/src/game/generated_197C20.c#L349)
(func_1516C934) now emits 141 of 201 words directly, up from 113.
The 288-byte frame and all 12 relocation bindings are unchanged.
The remaining 60 replacements cover instruction order and registers.

Two IDO-only labels mark line initialization and the text pointer reload
after drawing. They change the compiler's basic blocks without adding
branches to the C logic. The source keeps the line limit and overflow
behavior documented in [Note 3281](3281-game-multiline-window-match-20261218.md).
No new compilation or compiler flag is needed.

## Verification

- Both compiler profiles kept all ten neighboring functions and their
  bindings unchanged. The complete private object matched production.
- Tools 872a920f verifies each raw difference and relocation, the linked
  caller at ROM 0x199D0C, and the fitted slot at ROM 0x199DE4. The native
  harness locates the definition separately from its forward declaration.
- All three tests passed. The 144 combinations of text, style flags and
  command limits reached every instruction in both raw and retail code.
  Native runs passed at -O0, -O2 and -O3. Five mutations were rejected.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  the baseline. All 5,919 linked functions match with zero drift.
  The ledger has 66,823 modifying rows and 2,704 checks. Native names,
  Debugger floating point and assembly retention passed.
- The US ROM matched all 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`. No gameplay or hardware
  test was performed.
