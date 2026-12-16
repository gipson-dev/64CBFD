# 3133. Directional effect emitter

2026-12-16 · Game · [func_150E6B84](../../conker/src/game/generated_113D60.c)

The 172-word callback now matches retail. The C compiler emitted 165 words directly and seven checked substitutions placed three floating-point values in the retail registers.

## Call path

`func_150E68B0` creates a record using update selector 15 and copies its payload to offset `0x28`. The dispatcher [func_15149264](../../conker/src/game/done/game_1765E0.c) reads the signed byte at offset `0x11`. Slot 15 of `D_8008A4E8` holds `0x150E6B84` at `0x8008A524` in the ELF and offset `0x22EFE4` in the US ROM. The call at `0x151492B0` passes a single `struct260 *`.

Each update adds the rate times the frame delta to the pending count. A count of exactly one waits. Above one, each iteration emits an effect and subtracts one. A count of three therefore emits twice and leaves one pending. Both angular steps use the reciprocal of the initial count.

Each iteration samples two sines and constructs a direction at radius five. Two floating-point draws determine the width and height. Two integer draws select the subtype and lifetime. After the loop the callback wraps both phases and stores the remaining time.

## Verification

- The compiled frame is 232 bytes. The seven differences at word indices 38, 43, 48, 50, 51, 53 and 55 form one register permutation. Retail uses `f16` for the duration and `f12` and `f14` for the two increments. All seven guards rejected a deliberately incorrect input word. No instructions were added or removed.
- All 16 relocation sites matched. Ten GNU links compared five placements with the assembly reference. The other 28 functions, including the three assembly routines, retained their code and relocations.
- [Regression tests](../../tools/tests/test_game_directional_emitter.py) exercised 120 cases at two stack alignments against both retail and unpatched compiler output. Only the two division trap instructions were outside the tested paths. Both native 32-bit builds passed the same cases with undefined behavior checks. The tests rejected 16 instruction mutations. External calls use controlled responses, so these checks establish argument and state behavior without claiming gameplay coverage.
- Both the isolated and installed suites passed 248 tests. The dependency audit verified 11,403 unchanged helpers and fixtures.
- Production Make rebuilt one owner. All 1,454 other objects were byte-identical. The full ELF agreed with the independent reference link and image prediction. The 562 changed bytes comprise 521 code bytes and 41 metadata bytes. Seven symbol entries changed order. All 189,088 protected data bytes stayed fixed.
- The sampled PC-port output still has an empty stub. This does not establish which output is used by a running host build. No host code, Release files or saves changed.

Production ELF SHA-256 `95355b3815532321ccb3a0631278af17d311f0c349953401609bc14f74cf1de2`

Private evidence archive SHA-256 `1821d30120578acf9a936d15188592ed96647b5fe40608c5c5d2886a729c130d`

## Progress

Total **5,097 / 5,527 (92.22%)**, Game **4,424 / 4,854 (91.14%)**, zero address drift. At this denominator another 154 exact matches reach 95%.

Next inspect `func_150E7290` in the same file. Its caller `func_150A25D4` matches retail. [Note 924](924-game-probability-gated-random-dispatch-recovery-20261004.md) covers the recovered dispatch logic. The alternate emitter `func_150E76D0` also has [a recovered C body](937-game-random-edge-emitter-semantic-recovery-20261004.md) and still differs from retail.
