# Note 3414 - Motion and contact

## Behavior and reachability

The retail image contains an aligned pointer at ROM offset 0x22E374. The search found no aligned direct JAL. The routine uses the object in a0 and returns zero if a contact callback cancels processing. Otherwise it returns one. The active runtime caller has not been observed.

The routine saves the previous position for collision queries, updates gravity, position and rotation according to the motion flags, then handles floor, type-3 surface and wall contacts. It uses the previous Y coordinate for the first query. The second query uses an 812-byte temporary record and the previous position. When speed tracking is enabled, a speed above one enables reciprocal storage and, on wall contact, a direction byte. Callback names describe their observed paths.

## Byte comparison

IDO produces all 320 words directly from C with the retail 896-byte stack frame. The order of the three squared velocity terms and the order of the probe field stores matter for floating-point register allocation. The padder required no word adjustments. The complete 1,280-byte slot and both neighboring text ranges match the predicted image.

Tools commit `02fd3a3b` checks the linked function against a model over 3,072 cases. The MIPS checks cover argument registers, stack arguments, the vertex copy, surface fallback, callback cancellation, actor bytes and return values. Native GCC at -O0 and -O2 passed the same cases with selected field and call-count checks. Helpers are controlled. All 28 production regression tests passed. Live gameplay and hardware were not tested.

The predicted, isolated Make and production ELF SHA-256 is `39df84d2af7e7900a489910bc9fa4b889f50630edfcd2c0d5fd33a6fd1e1137d`. The prediction accounts for twelve reordered symbols in five groups with their string offsets. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,366 / 5,513 (97.33%). Game 4,693 / 4,840 (96.96%). All 147 remaining differences are in Game with zero address drift.
