# 3325 — Camera blend transition

`func_15128540` tests the return value from `func_15128030` at 0x15128568. The blend record begins at camera offset 0x7F4. State 1 snapshots distance, height and heading and falls through to the first sample of state 2. The countdown uses signed halfwords and clamps to zero after subtracting the frame step. Mode 0x40 skips heading interpolation. Cancellation and completion clear the transition and restore a heading sentinel of 999.

The completion path retains the actor pointer loaded into v0 at word 117. Neither `func_15048720` nor its angle helper `func_15048A70` writes v0. Unknown states leave the state halfword there. The GCC path returns those values explicitly. The retail compiler path preserves the original register lifetime. Only the zero/nonzero distinction is used by the caller.

IDO emitted 226 words with a 48-byte frame. 198 words matched directly. All 28 checked adjustments follow from rescheduling a countdown load, a floating-point zero, a constant and a helper argument, including the corresponding branch displacement. All 19 relocations remained unchanged. A stale expected word was rejected. Five pairs of linked objects agreed across different symbol biases.

Retail, raw and padded execution agreed on 1,536 cases. Native builds at -O0 and -O2 reproduced the same 48-word traces. The guest reached 214 of 226 words. The unsigned duration excludes the negative conversion path, finite headings were normalized before the second wrap loop, and a delay-slot load bypasses its duplicate. Fixtures covered nonzero durations only. The globals at 0x800A35A0 through 0x800A35A8 were checked against ROM offset 0x248060.

**Open dependency.** The call at 0x151281C4 still targets the placeholder `func_15124C38`. Retail stores the computed height through the non-null output pointer at 0x1512513C. The height helper also calls unmatched `func_1507C3E0` at 0x15124E64. Tests supply a controlled target height and simulate helper effects. This validates the transition in isolation. Integrated camera behavior and gameplay remain unverified.

All 44 other functions in the source unit and 5,947 other checked ELF functions were preserved along with 189,088 protected bytes. The independent link, isolated Make and production Make produced ELF SHA-256 `bd66d22dadb31b9b538f3b74fdd9772e0ad4b563d39f4e7e657247b0276fc1bb`. The regression suite passed 772 tests.
