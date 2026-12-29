# Game actor route width

[selectActorRouteDestination](../../conker/src/game_A28B0.c#L776) (func_15077508) emits 163 of 250 words directly, up from 159 in [Note 3378](3378-game-route-selection-guarded-match-20261219.md).

Compute horizontal distance before doubling the node radius. IDO now uses f18 for the width, saves it at SP+0x4C across the random draw and multiplies it by the result. Words 183, 195, 196 and 199 match directly. Five other expectations changed. The 136-byte frame, all 21 raw relocation sites and 209 neighboring functions remain unchanged. The eleven compiler warnings elsewhere in the translation unit were identical before and after the edit.

A trial with 84 guards placed different quantities in three slots at words 191 through 193. Keep the 87-guard version so each new direct match also carries the correct value.

The [tools regression](../../tools/tests/test_game_route_selection_match.py) at 8aa520c8 binds a fresh IDO compilation and compares every instruction against the raw stream recovered from the ledger. It checks callback 0x80086A78 and replays 864 cases against retail, comparing helper arguments, route fields and destination coordinates. Native 32-bit builds replayed 864 cases each at -O0, -O2 and -O3. Random draws, lookup and coordinate services were modeled.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
