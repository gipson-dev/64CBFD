# Trail, companion and sound parameter

## Game

`createTwinTrailEffect` (`func_150EEF80`) scopes the parent payload offset to the copy after successful allocation. All 259 words and 19 relocation sites match directly. This removes the 25 guards recorded for the [twin trails](3280-game-twin-trails-match-20261218.md). The existing timer provider declaration mismatch described there remains a native integration issue.

`emitCompanionBand` (`func_151DC6A0`) starts the descriptor scope after the first randomized point submission. The position is copied after that service can mutate it. All 135 words and 17 relocation sites match directly, removing 33 guards from the [companion presets](2952-game-companion-presets-c-match-20261209.md).

`scripts/verify-trail-and-companion.py` compares current IDO and padded objects against retail using the linked symbol table. Twin trails passed 144 guest cases, 144 native cases per profile and six controls. The companion preset passed 496 guest and 192 caller cases, including execution through the original 48-word caller. Native checks passed 416 cases per profile with eight controls. The companion oracle imports the archived n310 baseline and recipe. Service boundaries are modeled.

## Init

`setSoundParameter` (`func_1000F85C`) validates the handle before dispatching to its low-nibble slot. Parameter 0x10 converts cents to a ratio. Parameter 0x11 forwards existing ratio bits under 0x10. A local union carries the float bits without the old pointer cast. IDO produces 48 words and five relocation sites directly, removing 22 guards.

`scripts/verify-sound-parameter.py` exercises 1,440 cases including direct entry and all 19 retail call windows with prepared arguments and the actual delay slots. Handle validation, ratio conversion and posting are controlled services. Native checks passed 3,072 cases per profile and four controls. All three native suites ran at -O0, -O2 and -O3.

## Verification

The other 97 compact functions retained their bytes and relative bindings. The alternate Init profile also preserved its 53 neighbors. The final no-op now belongs to the Init symbol, increasing its size from 188 to 192 bytes. This was the only predicted change to its object and the ELF. Both predictions matched exactly. All other 1,474 objects, the map, binary and progress rows were identical.

All 5,919 linked C slots match with zero address drift. All 132 assembly slots remain. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The remaining 1,298 guarded functions use 92,876 rows.

Two Debugger screens tested 1,008 and 1,760 variants of the float formatter's exponent and zero checks. Neither improved on the current five-word register difference. No Debugger changes were installed.
