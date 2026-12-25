# Note end timing, trail records and actor defaults

The unguarded count advanced to 4,470 of 5,919 (75.52%). The remaining 94,950 guard rows cover 1,449 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151B77F4 | 105 | 5 | 11 | updateTrailRecord |
| func_1001ADA4 | 97 | 0 | 20 | checkVoiceNoteKill |
| func_151216F8 | 115 | 4 | 2 | applyActorTypeDefaults |

The trail callback used by the 0x15147740 dispatcher now takes the destination record pointer only after computing distance. The actor setup calls at generated_14D110.c lines 82 and 265 share the type defaults. Grouping the flag and three stores for types 2, 10 and 19 preserves their sequence. The sequence player at n_csplayer.c line 290 asks whether a voice still needs a kill. Scope the free-list head to the late note-end removal path. A note ending at the deadline stays queued.

scripts/verify-note-kill-trail-and-type-defaults.py checks 1,928 trail cases, 2,508 actor cases and 90 event queues per image. scripts/verify-native-note-kill-trail-and-type-defaults.py uses the current sources at O0/O2/O3 with 4,096 trail cases, 9,216 actor cases and four note-end checks per profile. The Game fixtures also reject wrong-code controls. Gameplay and audible output were not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
