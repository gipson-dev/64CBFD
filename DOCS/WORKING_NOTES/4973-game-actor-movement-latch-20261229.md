# Game actor movement latch

The movement and tilt handler at `func_15051558` now has the native
name `updateActorMovementAndTilt`. The call from `func_1504CB98` at
ROM 0x7DE7C still supplies the actor, horizontal coordinates and heading.
See Note 3594 for the movement transitions and tilt rules.

## Compiler comparison

When the actor leaves the latch, the state check now tests the result
of equality with 3 explicitly against zero. IDO emits XOR with 3 and
a branch on the result. The temporary register used by the comparison
aligns the following register assignments with retail. The guarded
comparison retains retail's constant load and branch to the same target.

The slot retains all 749 words, the 152-byte frame and 69 relocation
sites. Direct words increased from 545 to 640. Tools commit `1c63baa2`
derives all 109 guard rows from the IDO object, checks the two comparison
instructions and selects the regular compiler profile independently of
the caller's separate profile.

## Verification

- Run `python3 -B -m unittest -v tools.tests.test_game_actor_movement_15051558`
  under WSL with the US build. Raw and retail MIPS agreed in 2,048 cases
  with 10,091 helper events and 745 of 749 retail instructions reached.
- Each 32-bit native profile at O0 and O2 passed 512 cases covering
  678,604 bytes. Jump and tilt mutations produced 90 and 11 mismatches.
  The fixture models some helpers and does not establish live gameplay.
- Both compiler profiles, assembly processing and padding produced a
  byte-identical owner with 57 neighbors. The independent 3,208,096-byte
  ELF matched. Production retained all 1,475 object hashes, map, binary
  and progress.
- All 5,919 converted functions matched without drift. The 845 guarded
  functions use 72,374 modifying and 2,851 check-only rows. The complete
  67,108,864-byte US ROM verified against SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
