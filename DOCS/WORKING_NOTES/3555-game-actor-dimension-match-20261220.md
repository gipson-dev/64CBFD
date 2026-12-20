# Actor dimensions and nullable outputs

The helper in generated_A9260.c computes height, base radius and expanded radius. Special interaction states bypass ordinary scale handling. The three halfword writes occur in order, including when a caller supplies the same address twice. The adjacent list walker updates fields 0x114, 0x116 and 0x118.

## Compiler and schedule

The [scale reuse draft](3515-game-dimension-scale-reuse-20261220.md) supplies the production C. It emits 317 instructions with a 160-byte frame and matches 131 words directly after binding. The [shorter draft](3554-game-dimension-stores-20261220.md) remains a separate test of output ordering.

Tools `087d3faf` reconstructs the schedule from the IDO body without consulting the patch ledger or ROM. The schedule folds the scratch base into sp, puts the expanded radius in f20, preserves ra and the saved floating pair, reorders state 4 conversions, schedules the scaled writes and reuses each nullable destination load. The final likely branch loads ra on the null path. Production uses 186 expected-word changes and six additional relocation bindings for the three jump tables. All 317 instructions and 12 trailing zero bytes match retail. This is a guarded match.

## Evidence

Run `python3 -B -m unittest tools.tests.test_game_dimension_link_1507c3e0 tools.tests.test_game_actor_dimension_helper tools.tests.test_game_dimension_switch_1507c3e0_study` under Linux with Unicorn and the project build inputs. The tests check 122 table entries, 13 direct call sites, 8,192 guest comparisons per draft, 64 output pointer combinations, the real list walker and height caller, and native 32-bit behavior at -O0 and -O2. This does not establish live gameplay acceptance.

Independent prediction, isolated Make and production agree at ELF SHA-256 `a8e03905d3dc640673965577b0a9efa1d34accda85d34dad6146732d4b7567e6`. The four neighboring functions, 5,925 other linked functions, 1,454 unrelated objects and 189,088 protected data bytes were preserved. The host port has its own recompiled copies and was left unchanged.
