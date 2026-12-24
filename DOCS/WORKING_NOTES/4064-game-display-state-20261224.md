# Display state update matches without guards - 2026-12-24

The [display state updater](3392-game-display-state-match-20261219.md) begins allocation when the mode reaches 4 or the timer reaches 600 while the mode is nonzero. Declaring `startMode` after `timer` and comparing it on the left lets IDO reuse register s1 as the first BEQ operand at +0xF8. Reversing the literal comparison alone left the instruction unchanged.

Only that instruction changed in the raw owner, from 0x10710006 to 0x12230006. Symbols and relocations were unchanged. Removing the final guard preserved the complete padded object. The [object binding](4063-game-pool-bindings-20261224.md) still supplies the table at 0x800A71F0.

## Verification

Run `python3 -B scripts/verify-display-state.py` with the local US image, ELF, original display native fixture, Unicorn and 32-bit toolchain.

- Fresh compiler output matched all 304 linked and retail words and all five switch targets. The guest test checked four caller sites and exercised 420 cases per branch operand order.
- Native tests passed 420 cases each at O0, O2 and O3. Each rejected a control that started allocation in mode 3. Helpers were modeled and allocation was assumed to succeed. Gameplay and hardware were untested.
- Make rebuilt generated_1A6360.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,168 word guards across 1,684 functions and 4,231 guard-free functions (71.53% of 5,915).
