# Game controller loop bound

[pollControllerInputs](../../conker/src/game/generated_48FD0.c#L35) captures the unsigned 16-bit physical mask while computing the newly pressed buttons. The same value feeds both history stores. Compared with [Note 4954](4954-game-controller-physical-buttons-20261229.md), the physical loop end address and comparison now compile directly at word indices 147, 148 and 199. The only differences in 278 words are the rt field at indices 155, 158, 160 and 162. IDO uses v0 where retail uses v1.

## Verification

- Run `python3 scripts/verify-controller-poll.py` and `python3 -m unittest tools.tests.test_game_controller_poll_match` in the US build environment with Unicorn. Both callers passed. The tools test at de025489 checks the four register changes and 512 input cases on each of the raw and retail routines.
- The private native harness passed the same 512 cases each at O0, O2 and O2 with UBSan. It rejected an eight-bit mask, a read from the wrong button history and incorrect clearing of pending presses.
- Sixteen GNU link rebases passed. All seven neighboring functions and all 1,475 fitted objects remained unchanged. The independent and production ELF files agreed byte for byte.
- All 5,919 converted functions matched with zero address drift. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
