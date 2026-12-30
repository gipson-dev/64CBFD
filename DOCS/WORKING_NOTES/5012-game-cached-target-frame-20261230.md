# Game cached target frame

[updateCachedTargetImpact](../../conker/src/game/generated_E5E90.c#L387)
names `func_150B963C`, the one-argument callback at D_80089914[1].
It steers toward a cached target, handles a bounce and submits impact effects.
[Note 2549](2549-game-cached-target-terminal-callback-guarded-byte-match-20261118.md)
documents the original guarded recovery.

Moving dx, dy and dz beside targetZ and testing the squared distance directly
lets IDO allocate the original 384-byte frame. The old frame used 392 bytes.
Only the frame adjustments and 87 stack offsets changed. The descriptors
now start at sp+0x104 and sp+0x74, the extra data at sp+0xFC and the position
at sp+0x15C. All 63 relocations are unchanged. Of the 434 compiler words,
267 match directly. The other 167 still need guards, including four rows
that insert another word each to fill the 438-word slot.

## Verification

Run `python3 -B scripts/verify-target-terminal.py` in the US build environment.
The verifier translates the frame offsets back to the pinned historical layout
for the independent schedule check. It checks the current guard rows and
relocations against that schedule and runs the current raw instructions and
native C with the updated descriptor addresses.

- A separate negative check rejected 338 one-bit changes across all expected,
  replacement and inserted words.
- 1,920 guest cases visited all 434 raw and 438 retail words.
- 1,920 dispatch cases exercised the 16-word caller window.
- 256 factory cases covered the wrapper and all 11 memcpy instructions.
- 384 cases per native profile passed at -O0, -O2 and -O3. All ten deliberately
  altered versions failed as expected.

The private object and independent ELF matched the baseline. Production
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions match. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. No gameplay claim is made.
