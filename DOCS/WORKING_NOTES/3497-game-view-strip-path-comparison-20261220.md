# Selector 12 symbolic path comparison

2026-12-20 ? Tools `e7df308a` ? Follow-up to [3496](3496-game-view-strip-study-20261220.md)

The 597-word candidate for `func_1519B4B8` passed comparison with the 601-word retail slot on 125 setup paths and 16 paths through an arbitrary iteration. These counts enumerate branch choices, including combinations that may be infeasible for real inputs.

## Validation

The test compares branch predicates, external read sets with ordering relative to writes and calls, ordered stores, helper targets and arguments, the loop state and returns. It maps the cursor and sync locals between the two stack layouts. Equality with zero allows the operands to exchange places. The floating less-than test for texture wrap stays ordered. Branch-likely delay slots duplicate the skipped loads at indices 24 and 191 in both bodies. The test checks those duplicates explicitly.

The model assumes separate game buffers and excludes timing, floating exceptions and unused stack padding. All 16 single-instruction mutations were rejected. Under WSL, run the owner and path tests from `tools.tests.test_game_view_strip_1519b4b8_study.ViewStripStudy` in that order. The selector 2 and 3 owner regressions passed alongside them. All three dispatcher regressions passed separately with Windows Unicorn.

## Remaining work

Caching eye coordinates produced a 601-word, 312-byte-frame variant with only 18 aligned words. Its first call moved from index 100 to 97 and its copy call from 530 to 531. Retain the previous candidate and its eye reloads. Its first seven calls already align. Recheck the loop invariant for any successor, then run independent validation and whole-image gates. Production remains at 5,419 / 5,512.
