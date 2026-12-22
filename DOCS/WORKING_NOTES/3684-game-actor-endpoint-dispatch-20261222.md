# Actor endpoint dispatch - 2026-12-22

## Game slice 97AA0

func_1506AC8C was the last assembly include in generated_97AA0.c. Eleven direct calls come from func_15063B64, func_15065A5C, func_1506C460, func_15073FA0, func_15081E78, func_150C3230 and func_150C3994. The clip pair passed by func_15065A5C explains the opaque third parameter. The older declaration in game_EF410.c takes an integer for this word and passes zero. That declaration remains a host portability issue.

A signed index outside 0 through 14 leaves both endpoints untouched. A valid index publishes the actor's previous coordinates to D_800D1560 and the three floats starting at D_800CC254 to D_800D1570 even when the handler is null. The indirect call forwards the actor and payload. All 15 retail entries at D_80086110 are populated. The table models the two argument registers at the dispatch boundary. Individual handlers have different source signatures.

## Verification

IDO matched 38 words with 12 relocations and no guards. The final three zero words in the 41-word slot are alignment. The padded object matched the original. All 2,688 MIPS cases checked endpoint storage, invalid indices, payload forwarding and missing handlers. Slots 2 and 3 executed their real handlers through the calls to func_151BB61C and func_151BBA9C. The other handlers were intercepted at entry. Native tests used typed callbacks across 131,072 calls and rejected 16 mutations.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,618/5,618 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.

## Open emitter work

The private func_151A26EC candidate in slice 1CC440 has the retail 157-word length. Eighteen words remain different in temporary register selection after the second flip draw, starting at byte offset 0x1D4. Keep the two overlapping eight-byte payload copies and the original random order. No matching credit was taken.
