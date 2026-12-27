# Oscillator link payload

The Game constructor createSegmentedOscillator (func_151B8DB0) creates an effect, copies 36 bytes of oscillation state to effect + 0x170, then creates a record for the effect and child. See [Note 3253](3253-game-oscillator-constructor-match-20261218.md) for the callers and [Note 4421](4421-game-effect-pools-20261226.md) for the float bindings.

After saving the effect in the link, the C routine reuses the destination pointer for the 12-byte link payload at record + 0x18. IDO saves that pointer at sp + 0x40 across memcpy and reloads it to store the child at payload + 4. This removes the guards at 0x254, 0x448 and 0x44C. The constructor now matches 273 of 281 words directly after relocation. Eight scheduling guards remain at 0x1F4-0x1F8, 0x258-0x260 and 0x36C-0x374.

## Verification

- All 30 relocations agreed after binding the constant pool. The private object including its four neighbors and the independent link matched the production baseline byte for byte.
- Replayed the original 128 guest cases against the raw and linked constructor with modeled helpers. All 281 instructions ran. Cases covered six positions, both allocation failures and a null child. The 32-bit native harness passed at -O0, -O2 and -O3 and rejected six mutations. No gameplay or hardware tests ran.
- Tools commit 22e39787 checks the payload spill and the actual HI16 and LO16 pool relocations for the constructor and attachment scatter. All eight tests passed against the finished ELF.
- Focused production Make retained all 1,475 object hashes, the ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked functions matched with zero drift. The assembly inventory retained 132 slots and the complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

There are 90,166 guard rows across 1,077 Game, 57 Init and one Debugger function.
