# Init sound slot scan

[allocateSoundSlot](../../conker/src/init_EB00.c#L982) (`func_10010BE8`)
checks slot zero before advancing an unsigned index. The scan stops
before indexing slot 16. Both a busy voice and a reserved slot retry
the same bounds check. Declaring the handle before the slot pointer
also recovers its original stack location.

The compiler now emits 162 of 164 words directly, up from 106. All 23
relocations match. The two remaining guards at +0x234 and +0x23C save
and restore the voice pointer in t2 across alCents2Ratio. IDO chose
sp+48 and retail uses sp+56. Both frames are 80 bytes.

[The verifier](../../scripts/verify-init-sound-slot.py) checks the pointer
calculation, pitch call, paired stack accesses and final argument store.
Each guest stream passed 2,160 cases covering 162 instructions. Native
SDK32 checks at -O0, -O2 and -O3 passed 2,160 allocator cases, 1,447
Game cases and 772 caller cases per profile. Audio helpers were modeled.
Playback and hardware behavior were not tested.

All 53 neighboring compact definitions and the separately selected
nounroll and listener functions were preserved. Production Make retained
1,475 object hashes, ELF, binary, map and progress CSV. Guard counts,
native names, Debugger floating-point checks and assembly retention
passed. The 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
