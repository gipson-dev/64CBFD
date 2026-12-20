# Selector 2 attachment strip recovery - 2026-12-20

Tools `3827e07f` banks the [C candidate and dispatcher regression](../../tools/tests/test_game_attachment_strip_15197148_study.py) for `func_15197148` in generated_1C2C60.c. Production still has the placeholder. No guards, source installation or credit change.

## Distinguishing behavior

The dispatcher at 0x15147C4C uses selector 2 and pointer 0x8008A2AC (ROM 0x22ED6C). The renderer uses the producer's EffectRecord15196748 and EffectPayload15196438. It builds a local descriptor from D_800915B0. Its first field points to a local texture word. The descriptor copies byte 10 to byte 4 and bytes 4 through 9 to bytes 6 through 11, leaving byte 5 untouched.

When owner bit 1 is set, the initial pair uses the actor position, current phase and profile width at +0x5C. Otherwise it uses the preceding saved position and phase with the current sample's width. Each pair derives opacity from the unsigned mark and signed lifetime. The width division follows a zero check on the square root. On phase wrap the renderer copies the last pair before shifting both original U coordinates by 0x4000.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_attachment_strip_15197148_study.AttachmentStripStudy.test_owner` from 64CBFD under WSL, then `python -B -m unittest tools.tests.test_game_attachment_strip_15197148_study.AttachmentStripStudy.test_z_dispatch` with Unicorn. Both local tools import roots passed the owner build and neighbor check. The original dispatcher with helper simulations passed 256 comparisons of calls, descriptor contents, records, vertices, display lists and return cursors. The test compares the contents behind the material and sync pointers because the local offsets differ.

A separate local MIPS interpreter reached 555 of 556 retail words. The likely branch at 117 loads the head in its delay slot and targets 149. The other path jumps over 148. Native32 GCC at -O0, -O2 and -O3 matched all 256 retail fixtures. Five mutations were detected. No live rendering was tested.

## Matching handoff

The selected source matches the 556-word length and 312-byte frame but only 24 words match at the original positions. The candidate saves through f28 while retail also saves f30. The allocator call is at 33 versus retail 34. The sync byte is at sp+209 versus 221, and the material starts at sp+192 versus 200. Start with floating register lifetimes around the first width load and the two cross products. The first trial with shared scalar normals emitted 570 words and recomputed the second cross product after the zero test. Preserve the separate loop cross vector when testing alternatives.
