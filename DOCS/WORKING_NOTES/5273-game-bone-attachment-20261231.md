# Bone attachment packet scheduling - 2026-12-31

[updateBoneAttachmentEmitter](../../conker/src/game/generated_1BA1D0.c#L2068)
(func_15190898) initializes size and spin before acceleration. All three
fields belong to the same local packet and none reads the others.
The first helper still receives the fully initialized fields. Direct
matches increased from 359 to 365 of 449 words. The remaining 84
guards preserve register allocation and scheduling.

## Verification

- The main IDO object kept the 392-byte frame, all 60 neighboring
  routines and all relocation entries outside the target. The target
  retained 36 relocation sites. Production Make compiled the same unit
  with its standard, paired and branch profiles.
- The [emitter verifier](../../scripts/verify-bone-attachment-emitter.py)
  checked the callback at 0x8008BB28 and the linked US function.
  All helper targets were reached across 1,024 paired guest cases.
  Native -O0, -O2 and -O3 passed 1,024 cases each.
  No hardware or visual test ran.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
