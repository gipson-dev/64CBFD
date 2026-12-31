# Game type 0x64 timer schedule

`func_151041E4` in `conker/src/game/generated_131620.c` advances the
trigger, fade-in, hold and release states described in Note 2315.
The native name is `updateType64TimerFade`.

- Case-local values, explicit unsigned arithmetic and separate return
  labels recover the 72-byte frame and most of the instruction schedule.
  Both pointer reads precede the state write. A six-guard trial moved the
  write too early and was discarded.
- IDO now emits 171 words for the 170-word slot. Seven guards remain
  from 76. Four dispatch branches adjust for the omission. The trigger
  branch uses a non-likely delay slot to load 1, and raw word 46 loses
  the redundant load. All 24 relocation sites map without edits.
- Tools 77444ff9 passed nine tests, including 3,204 guest cases, 240
  connected walker cases, 44 interrupted accesses and 12 rebased links.
  Both padders rejected wrong words and unexpected relocations at all
  seven sites. The native harness passed 1,056 cases per optimization
  level (-O0, -O2, -O3) and rejected threshold and overflow mutations.
  These tests use modeled helpers. Gameplay was not tested.
- The rebuilt owner, all 1,475 production object hashes, ELF, map, binary
  and progress CSV remained identical. All 5,919 converted functions
  match with zero address drift. The 67,108,864-byte US ROM retained
  SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Native name,
  Debugger floating-point and assembly retention checks passed.
