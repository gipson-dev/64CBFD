# Trail factory returns and a clipping counterexample

2026-12-20 ? Tools `fb5ad269` ? Follow-up to [3502](3502-game-trail-child-stack-20261220.md)

## Factory writes

All four direct factory replays now return to their caller. They execute the constructor after the 340-byte copy, including the selected setup callback, child constructor and factory epilogue. The test supplies allocation, transform, sound and copy services. It observes only the sound handle at +304 and child pointer at +328 changing within the copied profile. The fourth factory copies eight additional bytes at +344. The fraction at +132 survives in all four runs. This check covers construction, not later gameplay writes.

## A miss with the original fraction

The fourth preset has fraction bits `0x3EDF3B65`. Use its recorded profile with the existing synthetic pending count for case 323, two identical newest samples and then a 1,024-unit segment. Start the ray just above x=0 and aim it along negative x. The test runs the retail ray setup at `0x150AC9C0`, triangle intersection at `0x150AD364` and result writes from `0x150AD1CC`. It skips an external service and substitutes a single synthetic triangle for the scene search.

| Hit distance | Stored clipped segment | Outcome in both MIPS bodies |
| --- | --- | --- |
| 2^-16 | 0 | Direction at sp+220 unwritten before emission |
| 2^-14 | 2^-14 | Child emitted with identical arguments and memory results |

In binary32 the gap below 1024 is 2^-14. Subtracting 2^-16 rounds back to 1024, so the clipping ratio becomes one. The stored profile length stays positive. All three surviving samples contribute zero and the scan misses its positive target. The negative test stops before reading the unwritten vector. This is a counterexample to a guarantee based on preset fractions alone. It does not demonstrate occurrence in an actual level.

## Validation and next decision

The three tests in [3500](3500-game-trail-constructor-and-native-validation-20261220.md) passed. The two extra trace cases run separately from the 512 paired cases and the unchanged native fixtures. Avoid assuming that a scan always succeeds in portable C. Preserve the observed retail path when qualifying the N64 build and make any host fallback explicit. No production or matching credit.
