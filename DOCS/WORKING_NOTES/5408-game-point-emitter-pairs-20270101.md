# Attachment point emitter

[emitAttachmentPointEffects](../../conker/src/game/generated_126F60.c#L474)
(func_150FA520) builds a trail, a burst and a particle at an attachment
point. Grouping five pairs of assignments on the same source lines
changes IDO's constant scheduling without changing the C tokens.

The compiler now emits 303 of 328 words directly. The guards at offsets
0xEC, 0xF4, 0xFC, 0x1F4 and 0x1FC were removed. The following word in
each pair has a new expected value. All 33 relocation bindings and
the other 16 raw functions are unchanged.

## Verification

- [The point emitter suite](../../tools/tests/test_game_point_emitter.py)
  passed on both the raw candidate and the production image. The private
  replay kept the linked values for all unchanged relocation sites and
  substituted the new raw words everywhere else. Each suite exercised
  27 direct and 27 caller cases. The SDK32 harness ran 48 modeled cases
  per optimization level at -O0 and -O2. No live gameplay was tested.
- The native name check allows implicit declaration warnings for this
  file because three helpers in neighboring effects lack prototypes.
  The separate emitter harness keeps warnings as errors.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5418-private.
