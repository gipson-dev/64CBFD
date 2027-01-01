# Init sound slot direct match

[allocateSoundSlot](../../conker/src/init_EB00.c#L982) (`func_10010BE8`)
indexes the sound slot table directly. Removing the local slot pointer
lets IDO use sp+56 for the voice pointer across the pitch conversion.
The store at +0x234 and reload at +0x23C now match retail. The compiler
emits all 164 words and 23 relocations directly with the 80-byte frame.

[The verifier](../../scripts/verify-init-sound-slot.py) requires identical
raw and fitted bytes and relocations, no guard rows, and the retail
pointer spill and reload. Both guest streams passed 2,160 cases covering
162 of 164 instructions. Native SDK32 checks at -O0, -O2 and -O3 passed
2,160 allocator cases, 1,447 Game cases and 772 caller cases per profile.
The tests use modeled audio helpers. Playback and hardware behavior
were not tested.

All 53 neighboring compact definitions and the separately selected
nounroll and listener functions were preserved. Production Make retained
1,475 object hashes, ELF, binary, map and progress CSV. Guard counts,
native names, Debugger floating-point checks and assembly retention
passed. The 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
