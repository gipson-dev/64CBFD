# Game cached target stores

[updateCachedTargetImpact](../../conker/src/game/generated_E5E90.c#L387)
names `func_150B963C`, the one-argument callback at D_80089914[1].
It steers toward a cached target, handles a bounce and submits impact effects.
[Note 2549](2549-game-cached-target-terminal-callback-guarded-byte-match-20261118.md)
documents the original guarded recovery.

[Note 5012](5012-game-cached-target-frame-20261230.md) restored the 384-byte
frame. Reversing the declaration order of the three random values places
the first result at sp+0x68 and preserves the second at sp+0x6C. The calls
still execute in the original order. Clearing field01 before initializing
the two halfwords and category recovers three more stores. All four writes
touch distinct bytes before the next call.

Only words 144 through 147, 216 and 219 changed. Five now match directly
and word 144 still needs a guard. IDO emits 272 of 434 words directly.
There are 162 remaining guard rows, including four with inserted words.
All 63 relocations are unchanged.

## Verification

Run `python3 -B scripts/verify-target-terminal.py` in the US build environment.
The verifier translates the independent stores and frame offsets back to the pinned historical layout
for the independent schedule check. It checks the current guard rows and
relocations against that schedule and runs the current raw instructions and
native C with the updated descriptor addresses.

- A separate negative check rejected 328 one-bit changes across all expected,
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
