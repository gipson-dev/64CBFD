# Game menu orbit direct match

[updateMenuOrbitCamera](../../conker/src/game/generated_20AE20.c#L3139)
now matches all 1,129 words and 108 relocation sites in both compiler
profiles. The frame remains 424 bytes. [Note 4853](4853-game-menu-orbit-camera-20261229.md)
describes the two schedules that previously required 102 guards.

IDO folds a jump before the first actor lookup and places the actor key
in the call delay slot. That removes 99 guards. Keeping the sample loop
and its waypoint call on one source line recovers the path length reload
before the two pointer advances. A multiline braced loop still needed three
guards in the full translation unit. Preserve this formatting when editing.

The [verifier](../../scripts/verify-menu-orbit-camera.py) rejects any ledger
rows for the function and compares all raw words and relocation sites
directly to the fitted object. It checks the linked slot and calls the
handler through the retail wrapper at 0x1512A360. All 512 paired cases
agreed across 173 retail block starts. Native -O0 and -O2 each reproduced
3,015,752 bytes over 512 cases. The native fixture replays guest sine
results. These checks do not establish live menu or hardware behavior.

All 58 neighbors stayed unchanged in both compiler profiles. Private
padding and linking reproduced the object and ELF. Focused Make retained
all 1,475 object hashes, ELF, map, binary and progress CSV. The complete
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port uses separate generated sources. No port or Release files changed.
