# Game strip renderer scheduling ? 2026-12-31

The two renderers share [generated_1C2C60.c](../../conker/src/game/generated_1C2C60.c).
Each now emits six more retail words directly. Both still need guards.

| Renderer | Selector | Direct words before ? after | Modifying guards before ? after |
| --- | ---: | ---: | ---: |
| [drawAttachmentHistoryStrip](../../conker/src/game/generated_1C2C60.c#L976) (func_15197148) | 2 | 199 ? 205 of 556 | 357 ? 351 |
| [drawViewFacingTrailStrip](../../conker/src/game/generated_1C2C60.c#L2682) (func_1519B4B8) | 12 | 352 ? 358 of 601 | 249 ? 243 |

The IDO-only scaleInitialNormal label separates the initial width division
on the nonzero-length path. The second renderer reads the independent
eye components in X, Z, Y order. A larger attachment saving changed store
order on a checked path and was discarded. A separate trigger-volume
candidate used a coordinate before initialization and was also discarded.

## Verification

- All three IDO profiles preserved the other 67 functions. Both frames
  remain 312 bytes with no slot padding. The relocation counts remain 13 and 22.
- Tools commit 09afe470 updates the strip studies. All 12 tests passed across
  the attachment, view, ring spawn, trail update and native trail suites.
  Each strip had 288 guest dispatch cases. Symbolic comparisons covered
  14 attachment and 125 view setup paths plus 16 loop paths each.
  The path sets leave attachment word 148 and view words 24 and 191 unvisited.
- The native SDK32 owner object matched at -O2. At -O0 only the Y and Z
  calculation order changed in disassembly. No live graphics or hardware test ran.
- Production Make rebuilt the shared owner. All 1,475 object hashes, ELF,
  map, binary and progress CSV matched the frozen baseline. The linked count
  remains 5,919 of 5,919 with zero drift. Guard checks, native names,
  Debugger floating-point tests and assembly retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 59,083 modifying rows and 2,673 checks. Across all sections,
65,727 modifying rows and 2,704 checks remain. No assembly or conversion
classification changed.
