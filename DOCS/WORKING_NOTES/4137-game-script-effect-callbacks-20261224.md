# Script, effect and sound callbacks

The unguarded count advanced to 4,402 of 5,919 (74.37%). The remaining 95,885 guard rows cover 1,517 C functions. At this denominator 38 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1507A100 | 25 | 12 | 6 | writeScriptPathHalfword |
| func_150718E4 | 45 | 13 | 10 | emitRandomActorMatrixEffect |
| func_150F7E20 | 78 | 8 | 3 | updateSineEffectScale |
| func_15104FF8 | 46 | 4 | 4 | restartMapParticleSound |

The four callback addresses occur in the extracted image at offsets 0x22B504, 0x22ADA8, 0x22E808 and 0x22F44C respectively. No direct JAL to these addresses appeared in the image. The recovered signatures and retail symbols stay in place.

Inlining the selected path node, random matrix selector, sine result and reloaded sound source restored the original schedules. The script combines a signed high byte with the low byte using multiplication to avoid shifting a negative signed value. The actor callback reads a random byte from the four-byte selection table and overrides the transformed height. The sine callback stays active at exactly zero remaining time. The sound callback reloads the source after stopping playback, including when that call replaces the source.

Run python3 -B scripts/verify-game-script-effect-callbacks.py for 194 raw words, 37 relocations and 15 cases per image with modeled helper calls. Run python3 -B scripts/verify-native-game-script-effect-callbacks.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks. Only the guest test exercises the original null matrix base with low flag bits set to 15. Native coverage uses valid matrix storage for calls to the transform helper.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
