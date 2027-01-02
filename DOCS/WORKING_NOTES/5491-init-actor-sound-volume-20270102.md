# Positional sound volume width

[playActorPositionalSound](../../conker/src/init_EB00.c#L718) now accepts
a signed 32-bit volume throughout the shared header and local declarations.
Direct playback takes the low half. Positional playback receives the whole
word. IDO emits 0x8FAB0058 at +0x168 in place of 0x97AB005A, removing
one guard. Five remain, including a word omission. The C return on actor
deactivation remains zero as described in Note 4584.

## Caller checks

The two changes identified in [Note 5490](5490-init-actor-volume-width-20270102.md)
are resolved. A u16 playbackVolume local in func_151BB0E0 preserves both
compiler profiles. In [dispatchAnimationSound](../../conker/src/game_981E0.c#L615)
the explicit volatile halfword read on surface 8 restores the 244-word
layout. Fourteen existing guard inputs changed. Their targets, offsets
and the count of 171 guards stayed fixed. The other 325 routines in the
unit and the 53 Init neighbors retained their raw code and bindings.

## Verification

- The [actor sound verifier](../../scripts/verify-actor-sound.py) passed
  504 ordinary and 1,512 upper-bit cases per raw and retail MIPS stream.
  The upper-bit cases test the interface. Actual gameplay use is unknown.
- SDK32 passed 2,560 actor sound cases and 4,096 animation dispatch cases
  per profile at -O0, -O2 and -O3 with simulated providers.
- A separate Unicorn check compared old and new raw Game call arguments
  and return addresses in 4,096 cases across the changed playback sites.
  It ran the affected instruction blocks with simulated inputs and call
  targets, without replaying the full animation routine on MIPS.
- All eleven padded objects matched. The production comparison covered
  1,475 objects, ELF, normalized map, binary and progress data.
  All 5,919 linked C functions match. The 67,108,864-byte US ROM matches
  SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
  This was an incremental build. Audible behavior was not tested.
