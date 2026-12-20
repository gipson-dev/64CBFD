# Actor dimension output stores - 2026-12-20

Tools commit `4b13cefa` adds a third private IDO layout for `func_1507C3E0` alongside the [two earlier drafts](3534-game-dimension-output-branches-20261220.md). The new draft uses separate stack floats for height and base radius. A one-element clear array and unused spacing are compiler experiments. The original local declarations remain unknown.

The 160-byte frame holds the clear at 0x64 and the two published floats at 0x98 and 0x9C. The first two null checks use the argument slots for both the test and store. The last saves the incoming radius destination for the store. All three halfword stores now land at words 296, 304 and 311. The first two branch-likely instructions at 290 and 298 load the next destination in their delay slots.

The draft emits 314 of the expected 317 instruction words by length, with 105 direct matches. The scale reuse draft still leads with 131. Of 49 retail branches, 47 agree on position, primary opcode and destination. The scaled path falls through at 287. The last null test at 306 uses an ordinary branch to 312 instead of a likely branch to 313. Investigate why retail saves ra and f20 and restores them in the longer epilogue. No visible call in the retail body explains those saves.

Run `python3 -B -m unittest -v tools.tests.test_game_dimension_switch_1507c3e0_study` on Linux with Unicorn and the local IDO inputs. All six tests passed. The new draft matched all 122 switch entries, preserved four neighboring functions and passed 8,192 paired guest comparisons including separate alias and caller probes. Its bound code SHA-256 is `9d66afbbf094b342437d9297d901bb92afb610157c626a53838d4347c8124187`.

No production source or ledger changes. The new layout still needs isolated linking and native validation before adoption can be considered.
