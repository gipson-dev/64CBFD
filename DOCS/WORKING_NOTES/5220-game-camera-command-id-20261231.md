# Camera command ID scheduling ? 2026-12-31

[processCameraCommands](../../conker/src/game/generated_15BD90.c#L70)
is the native alias for func_1512E8E0. Assigning the new command ID
before clearing the pending field restores five retail instructions
at offsets 0x5C, 0x60, 0x64, 0x68 and 0x70. The branch-likely delay slot
loads the command kind only when the IDs match. Both transition fields
are set before the first event reset call when the ID changes.

The compiler emits 1,228 of 1,352 words directly. The remaining 124
guards are unchanged. The 216-byte frame, all 87 relocations, neighboring
function, data sections and fitted object matched the baseline.

## Verification

- Tools commit 97a4808e checks the ten raw instructions from the ID
  loads through the last store before the event call against the US ROM.
  A separate Unicorn run checked 343 combinations of previous ID,
  incoming ID and command kind at the branch. It verified the exit PC,
  delay-slot register, camera writes and call arguments.
- Native builds at -O0 and -O2 matched the recorded 8,192-case digest
  with and without the alias header. This uses mocked helpers. The
  [previous camera note](3329-game-camera-command-processing-match-20261218.md)
  describes the no-projection fallback. No live gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger float and assembly retention passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game retains 59,036 modifying guards and 2,673 checks. The project retains
65,680 modifying guards and 2,704 checks.

## Owner ray audit

The 16-byte displacement in createOwnerRay cannot be resolved by simply
moving the full payload from SP+0x88 to SP+0x98. Its 0x6C bytes would
extend through SP+0x103 in a 0xF8-byte frame. The owner snapshot must
survive the factory call. Keep the full objects and copy bounds described
in [note 2948](2948-game-owner-ray-constructor-match-20261208.md).
No owner-ray source or guard changed.
