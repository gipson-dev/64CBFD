# Game controller button snapshots

[pollControllerInputs](../../conker/src/game/generated_48FD0.c#L35) now holds the physical button mask in a loop-local unsigned 16-bit variable. A separate unsigned 16-bit mask holds the final input after optional recorded playback. IDO emits the second history loop directly. Only the physical loop still needs register guards at zero-based word indices 147, 148, 155, 158, 160, 162 and 199.

## Verification

- Run `python3 scripts/verify-controller-poll.py` and `python3 -m unittest tools.tests.test_game_controller_poll_match` in the US build environment with Unicorn. The verifier checks 278 words, 60 raw relocations and both callers. The tools test at revision 23d35850 checks the seven remaining offsets and runs 512 cases on each of the raw and retail routines.
- The private native harness passed the same 512 fixtures each at O0, O2 and O2 with UBSan. These cover duplicate port mappings, signed player counts, pending presses, axis thresholds and recorded playback. No hardware test was performed.
- Sixteen GNU link rebases passed. All seven neighboring functions, the fitted object and the other 1,474 objects remained unchanged. The independent and production ELF files agreed byte for byte.
- The linked recount found 5,919 matches and zero address drift. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
