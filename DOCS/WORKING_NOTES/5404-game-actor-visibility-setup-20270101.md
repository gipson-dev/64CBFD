# Actor view visibility setup

[updateActorViewVisibility](../../conker/src/game/generated_58F80.c#L1291)
(func_1502E4C4) now starts the distance assignment on the mode selection
line. IDO schedules the projection setup differently with this line break.
The C tokens, branch direction and delay slot behavior are unchanged.
A candidate with 22 guards reversed the branch and was set aside.

The compiler matches 311 of 334 words directly. Offsets 0x27C and 0x288
no longer require guards. Words 160 and 163 have new expected values.
The 144-byte frame, 40 relocations and 37 neighboring functions are preserved.

## Verification

- [The verifier](../../scripts/verify-actor-view-visibility.py) checked the
  caller at 0x1502BE00 and 36 projection setups each for raw and linked code.
- Across 2,048 guest cases per stream, actor bytes and helper calls agreed
  for retail, previous raw, new raw and linked code. Native SDK32 checks
  passed at -O0, -O2 and -O3. Four deliberate mutations were detected.
  The models cover bounded inputs. Live gameplay was not tested.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5409-private.
