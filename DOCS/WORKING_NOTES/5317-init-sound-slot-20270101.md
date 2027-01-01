# Init sound slot frame

[allocateSoundSlot](../../conker/src/init_EB00.c#L982) (`func_10010BE8`)
uses the incoming mix byte for the adjusted effect level. It retains
the full sound word in the slot and masks the ID for validation and
playback. Removing two temporaries restores the 80-byte retail frame
from 88 bytes. Parameter names now identify the requested handle, sound,
volume, pan, pitch in cents, mix and bus.

Direct matches increased from 91 to 106 of 164 words. Fifteen guards
were removed, thirteen expected words changed and no guard was added.
The compact object retained 23 relocation sites and 53 neighboring
definitions. The two separately selected routines in the nounroll and
listener profiles also retained their bytes and bindings.

Run `python3 -B scripts/verify-init-sound-slot.py` from the repository root.
The verifier checks raw and fitted words, relocations and the retail
slot. Both guest streams passed 2,160 cases covering 162 of 164 words,
including handle wrap, slot exhaustion, mix boundaries, callback changes
and argument homes. Native SDK32 checks at -O0, -O2 and -O3 passed
2,160 allocator cases, 1,447 Game cases and 772 caller cases per profile.
The fixtures model the audio helpers. Playback and hardware behavior
were not tested.

Production Make preserved all 1,475 object hashes, ELF, binary, map and
progress CSV. Guard counts, native names, Debugger floating-point checks
and assembly retention passed. The 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
