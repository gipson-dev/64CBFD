# Game actor switch exits

| Native name | Retail symbol | Words | Guards before | Guards after |
| --- | --- | ---: | ---: | ---: |
| [dispatchActorReaction](../../conker/src/game/generated_1C1150.c#L336) | func_15194BF0 | 100 | 13 | 4 |
| [notifyTargetAndCreatePreset](../../conker/src/game/generated_1C1150.c#L469) | func_15194FF4 | 123 | 12 | 4 |

The final stores in both switch arms lead directly out of the function.
A labeled return at each store lets IDO schedule the return-address reload
in the branch delay slot and resolve the earlier branches without inserts.
The four remaining rows per function bind two HI16/LO16 pairs to the
retained GameData tables. Neither function gains guard-free credit.

The camera flash caller still passes its local state to the reaction.
The two preset wrappers pass attachment off and on respectively.
The direct caller in game_83300.c requests attachment. No ABI changed.

## Checks

- Run `PYTHONPATH=. python3 scripts/verify-actor-switch-exits.py`
  from the repository root. The raw objects differ from the fitted slots
  only at the eight table references. Binding the fitted words reproduces
  the ELF and retail slots at 0x1C20A0 and 0x1C24A4.
- Native SDK tests passed at -O0, -O2 and -O3. Six cases cover the
  type 22 fallthrough and type 124 detachment. Another 64 vary target ID,
  actor link, allocation success, preset mode, source and attachment.
  Collaborators are stubbed. These tests do not cover gameplay.
- The private build included both actor trail objects. The production
  rebuild preserved all 1,475 objects, ELF, map, binary and progress CSV.
  The linked count remains 5,919/5,919 with zero drift.
  The US ROM retains SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- The existing pointer/integer warning at the call to func_15194DA4
  is outside these two switch bodies and remains open.
