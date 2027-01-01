# Direct actor reaction and preset switch tables

| Native alias | Function | Words | Table entries | Guards removed |
| --- | --- | ---: | ---: | ---: |
| [dispatchActorReaction](../../conker/src/game/actor_reaction.c#L11) | `func_15194BF0` | 100 | 116 | 4 |
| [notifyTargetAndCreatePreset](../../conker/src/game/actor_preset.c#L18) | `func_15194FF4` | 123 | 145 | 4 |

The generated 1C1150 owner now uses the existing Makefile literal-unit
support for each switch pair. IDO places each first table at offset zero.
The second tables follow at +0x174 and +0x1E8, exactly the distances
between the retail symbols. No instruction or table entry needs correction.
The helper declaration for func_15136C3C now agrees with its void return,
actor pointer, six byte arguments and signed context in game_161520.c.

[The verifier](../../scripts/verify-actor-switch-exits.py) compiles each
unit and checks all 12 relocation sites per function, the raw code against
the production object, linked slots, and every jump-table destination in
the ELF and retail image. Guest tests dispatch all 256 IDs per function
with helper calls stubbed. Native tests exercise six detach paths and 64
preset cases per profile at -O0, -O2 and -O3. Prior behavioral evidence is
in [Note 3817](3817-game-actor-reaction-20261223.md) and
[Note 3818](3818-game-actor-preset-20261223.md).

The owner object changed as expected. Its two second-table loads now
carry compiler offsets and four relocations refer to the first table
of each pair. All 27 neighboring functions retained their words and
bindings. A private link reproduced the production ELF and binary.
Actual Make reproduced the predicted owner object, retained all 1,474
other object hashes, and preserved the ELF, map, binary and progress CSV.
The linked recount found 5,919 exact matches. The 67,108,864-byte US ROM
retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
