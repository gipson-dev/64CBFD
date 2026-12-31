# Game ground oscillator schedule

[notifyOrCreateGroundOscillator](../../conker/src/game/generated_1D6E80.c#L647)
(`func_151AADF8`) notifies an existing effect or constructs an oscillator
after a successful ground query. The original dispatcher selects callback
slot 14. The notification path now emits its return-address reload directly.
Separating the random draw from the scale calculation and reordering
independent descriptor assignments recovers the initialization schedule.
The three integer random draws retain their order.

IDO now emits 166 words in a 192-byte frame without insertions. Ten
guards remain from the previous 50. Six reorder base and range loads
and stores, including the relocation pair for D_800A8FE4. Four move two
random draw spills and reloads down one word. The callback stays guarded.

## Verification

- Run `PYTHONPATH=. python3 -m unittest tools.tests.test_game_ground_oscillator_schedule`
  after the build. All three tests passed. The fitted object and linked
  664-byte slot at ROM 0x1D82A8 reproduce the saved reference.
- Raw and retail MIPS each passed 1,094 guest and 228 dispatcher cases.
  The seven-path comparison matched three paths before normalizing private
  spill locations and all seven afterward. A stale spill failed as expected.
- A private SDK32 replay passed 608 cases per profile at -O0, -O2 and -O3.
  All six negative controls failed as expected, including reordered draws.
  These checks use bounded helper models and do not cover live gameplay.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match with zero drift.
  The 67,108,864-byte US ROM retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
  Debugger floating-point checks and assembly retention checks passed.
