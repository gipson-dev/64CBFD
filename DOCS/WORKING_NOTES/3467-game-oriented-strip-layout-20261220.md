# Oriented strip layout study - 2026-12-20

The private C version of `func_1513FAB4` in tools `84e84b8e` now has the retail 336 words and 152-byte frame, up from a 337-word version with a 128-byte frame. All five call offsets and branch targets align. The cross product call moved from byte 396 to 444. Only 96 words agree after binding, leaving 240 differences.

Run `python3 -B -m unittest -v tools.tests.test_game_oriented_strip_1513fab4_study` from the repository root under WSL. All four tests passed. The full translation unit preserved 58 neighboring functions and the constant pools. Owner warnings fell from 44 to 40 with no new diagnostics.

The model checked 587 retail cases and 582 nonprivate candidate cases. The 32-bit native tests and mutation controls passed. A separate emulator comparison passed 3,456 cases with controlled helper inputs. The caller inventory covers three call sites. Caller execution and private stack aliases remain unqualified.

Next compare component lifetimes and stack spills after the cross product. Keep the pointer return and caller edits private until the instruction differences are understood and the padding, caller, full-image and production checks pass. No production or count change.
