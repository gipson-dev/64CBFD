# Note 3342 - Capture queue processing

`func_151742EC` retires completed capture requests and submits newly queued positions for view zero. A decoded depth difference below 300 permits the color update. Callback index -1 suppresses dispatch. The second pass uses half-open viewport bounds.

## Interface and limitations

The only direct caller, `func_1510B9D0`, passes a signed halfword in a full argument register. Its declaration still uses s16. The recovered definition uses a volatile s32 to preserve the retail word spill and reloads. This works at this MIPS call site but the C declarations need reconciliation for portable builds. Projection uses `func_1501A764`. The display helper `func_15173D00` remains a zero-return stub in this owner. The callback targets are unresolved. No gameplay acceptance is claimed.

## Match and verification

IDO emits 191 words with a 184-byte frame. The 128 expected-word guards normalize register assignments, instruction order, branch distances and relocation positions. Two extra words restore the depth copy and the callback delay-slot nop. All 193 guarded words match. Seven link placements passed. Stale word and relocation tests at +0x50 both failed as intended.

The unguarded candidate matched retail across 2,048 guest cases with simulated helpers and 2,048 with retail projection and display routines. Both used controlled callbacks. Another 512 four-phase cycles used the retail queue with callbacks disabled. Native 32-bit O0 and O2 replayed 2,048 fixtures with four detected mutations.

The prediction includes the symbol size change from 12 to 772 and the adjacent symbol and string table swap of D_800DD340 and osContStartReadData. The independent image, private Make and production ELF agree at SHA-256 `26b2321c072763056837f57ee2a77a26cf52da96431e2f26cee383e1d12b5aa2`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,304 / 5,526 (95.98%). Game 4,631 / 4,853 (95.43%).
