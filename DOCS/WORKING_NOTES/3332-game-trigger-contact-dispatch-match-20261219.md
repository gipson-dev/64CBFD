# Note 3332 â€” Trigger contact dispatch

The guard-assisted match covers `func_150A11C4`. The production recount leaves 231 Game functions.

The camera interpreter calls this routine with an actor. It checks cached regions and forced contacts across three 64-bit masks, selects a region by priority, updates contact history and dispatches record commands. The camera declaration now returns void. The selector `func_15080500` takes the fifth argument stored in the call delay slot at 0x150A1C10. It ignores that field. Its 5,312-byte object stayed identical.

## Match boundaries

The paired IDO compile uses `-Wo,-rege,7` in the generated assembly slice rule. The raw 224-byte frame, 27 calls and both switch tables fit the original layout. 314 of 759 linked words match directly. The ledger has 447 checks including relocation changes. Adding 36 switch entries shifts the compact table for `func_150A25D4` by 144 bytes. Only its expected input at +0x34 changes, preserving the emitted instruction. All 27 neighboring functions and 173 neighboring relocations stayed fixed.

The padded function matched 759 words and 89 external relocations. Twelve link placements included biases 0x4F48 and 0x4F5C to check high-half carry. Both stale-word and stale-relocation controls failed as intended. All 12 internal-label and PC16 tests passed under WSL.

## Behavior and limits

Four guest suites ran 2,048 cases each with no differences. A 640-case trace covered the branch outcomes and switch destinations. Seven negative controls detected changes. Native checks used 2,048 fixtures at -O0 and -O2. The selector was separately checked over 2,323 cases with four fifth-argument patterns. Most external calls were mocked. Path checks assume stable nonaliasing inputs, valid tables of at most 192 records and no exceptions. A retail prefetch can read a discarded mask on a skip.

For actor slots below 16 the routine reads saved contact history. For higher slots retail can consume prior stack contents at sp+0x80. GCC builds require a host implementation of `triggerPreviousMaskAtStackOffset`. No PC port or gameplay acceptance is claimed.

## Production evidence

Isolated and production Make each ran five compiles. Their maps agreed and both ELF files matched the independently predicted SHA-256 `81959a0010567ba7225f5f6253279cbcb3bc2cc55c90324380c72e7d69f99194`. All 1,454 other objects, 5,947 unrelated functions, 189,088 protected bytes across 720 owners and all progress CSVs stayed unchanged. A repeat dry run planned no compiler work.

Total 5,295 / 5,526 (95.82%). Game 4,622 / 4,853 (95.24%). Init 492 / 492 and Debugger 181 / 181. Zero address drift.

The end comparison in `func_150A2864` now uses the address of the shared pointer symbol `D_800D3270` instead of a conflicting array declaration. Its emitted code is unchanged. The scoped Graphify refresh checked 39 definitions across three files and retained all 113,391 prior node IDs.

## Next candidate audit

In `conker/asm/D4450.s`, `func_150A70C0` spans 66 words through 0x150A71C4. As [Note 2970](2970-game-interior-label-inventory-and-retail-layout-reconciliation-20261210.md) records, `func_150A717C` is an interior label. Three quadrant branches jump there with live FPU state. Keep the two labels together.

The routine adds a scaled, rounded wave displacement to the signed halfword at offset 2 of each 16-byte vertex, using the fifth argument as the source array. The lookup folds an 8-bit index around the quarter-wave table at D_8009A220. It advances the phase at offset 0x10 by the signed byte at 0x12 and masks it to 12 bits. The loop checks its end after writing. Check positive counts, FCSR rounding and aliasing at call sites before attempting a C replacement. The unusual pre-frame store and trapping arithmetic suggest handwritten assembly. No matching credit was added for this routine.
