# Game recorded input playback - 2026-12-27

[applyRecordedInputSample](../../conker/src/game/generated_20A990.c#L154) (func_151DD8C0) now emits all 43 words and 12 relocations directly under the existing IDO profile. Capturing Start first, combining the recorded buttons before clearing the gap and naming the current tick sample recovered the register lifetimes. Expressing the six-byte stride with sizeof(*record) and a wrapping byte offset recovered the last five t8/t9 assignments. All 40 guards from [Note 1704](1704-recorded-input-step-match-20261024.md) are removed.

## Verification

Run [verify-recorded-input-step.py](../../scripts/verify-recorded-input-step.py) in the project WSL environment.

- A fresh compile matched the fitted code and bindings. The linked slot including its alignment word and the 15-word controller window match the US image. The sole direct call is at ROM 0x493B4. The old harness assumed a stub caller. The new verifier exercises the actual polling gate and both playback paths in 4,080 cases.
- All 43 instructions were visited across 2,720 guest cases including eight alias layouts. The verifier also checked 156 interrupted access sequences. Native testing covered 1,728 cases per optimization level (-O0, -O2, -O3) and rejected eleven mutations. Native tests use allocated records. Extreme wrapping addresses are guest-only. No gameplay test ran.
- The other three functions in the object were unchanged.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,385 to 83,345 rows across 979 guarded functions (923 Game, 55 Init and one Debugger). Functions without guards rise to 4,323 of 5,246 Game (82.41%) and 4,940 of 5,919 overall (83.46%).
