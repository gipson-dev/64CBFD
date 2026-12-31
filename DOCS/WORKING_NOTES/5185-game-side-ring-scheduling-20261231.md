# Game side ring emitter scheduling - 2026-12-31

[emitSideRingSamples](../../conker/src/game/generated_1CC440.c#L267)
(func_1519F7F0) emits 349 of 415 words directly, including relocation
metadata. The [prior version](4856-game-side-ring-emitter-20261229.md)
needed 91 guards. The remaining 66 include six literal bindings.

Caching phase in the completed length calculation's local restores
the floating register allocation. An IDO-only label after both velocity
updates keeps the floor comparison literal at words 298 and 299.
Comparing tail to head aligns the branch operands. The frame remains
280 bytes. The other 35 raw functions and the literal pool are unchanged.
The entire fitted object with its three additional units is identical.

## Verification

The [emitter verifier](../../scripts/verify-side-ring-emitter.py) checks
the raw digest, all 15 relocation sites, guard rows and US code bytes.
Retail, raw and fitted code each passed 568 cases covering 407 words,
2,048 connected queries and 32 dispatch cases. Floating operations,
provider arguments and all eight transition bytes agreed. Cleanup probes
stop before the retail low-address stores at 0x5C and 0x64.

The six native SDK32 profiles each passed 343 cases with UBSan. All 12
negative controls were detected. Opaque transitions and nonfinite inputs
are excluded. The existing inverseLength warning remains for an excluded
state with excess phase and insufficient motion. Hardware fault behavior
and live gameplay were not tested.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without drift. The ledger
contains 66,504 modifying rows and 2,704 checks. The 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
