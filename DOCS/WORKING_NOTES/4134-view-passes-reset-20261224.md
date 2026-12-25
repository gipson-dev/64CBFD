# View render passes and camera state reset

The unguarded count advanced to 4,391 of 5,919 (74.18%). The remaining 95,987 guard rows cover 1,528 C functions. At this denominator 49 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150195A0 | 215 | 42 | 5 | appendViewSceneAndOverlayPasses |
| func_151218C4 | 66 | 2 | 4 | resetActorViewState |

The view renderer takes the address of the viewport base after updating the selected view. The caller in game_45B80 consumes the returned display-list cursor. The camera reset now uses the same ordinary memory access as its sole direct caller func_15120158. The local overlay declaration, call and definition agree. Removing the extra volatile qualifier also removed four casts that discarded it. The caller's other volatile accesses are untouched. The reset still occupies 66 executable words and one alignment word.

The inferred aliases in conker/include/cbfd_function_names.h preserve retail symbols. Run python3 -B scripts/verify-view-passes-reset.py for 281 raw words, 44 relocations and 10 guest cases per image. Tests cover four early returns, both layer orders, the viewport and matrix commands, blocked and pending resets, special actor modes, angle truncation and cleanup. External helpers are modeled. Run python3 -B scripts/verify-native-view-passes-reset.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks. These tests do not establish visual camera behavior.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
