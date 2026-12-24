# Actor part bursts match without guards - 2026-12-24

Three strict IEEE compilation units under `conker/src/game/translation_units` recover the complete literal pools. The shared spawn and configuration layouts live in `include/game/actor_parts.h`.

| Routine | Source | Words | Frame bytes | Relocations | Pool | Floats | Guards removed |
| --- | --- | --- | --- | --- | --- | --- | --- |
| [func_15138E98](3891-game-actor-part-effects-20261223.md) | actor_part_burst.c | 440 | 552 | 61 | D_800A48C4 | 13 | 8 |
| [func_15139768](3892-game-scaled-part-burst-20261223.md) | scaled_part_burst.c | 387 | 464 | 48 | D_800A4900 | 8 | 2 |
| [func_1513A5E0](3777-game-two-resource-burst-20261222.md) | two_resource_burst.c | 64 | 104 | 13 | D_800A4960 | 4 | 2 |

The six floats between the two spin pairs in the first routine are speed, angle and drag parameters. Restoring their literal expressions reproduced the gap. Two spellings of the same drag value keep IDO from merging separate entries. The shared burst now retains compiler relocation order for its two resource addresses.

In the primary compact object the four loads in func_15139D74 moved back 20 bytes in the pool. The four loads each in func_1513A6E0, func_1513ABB8 and func_1513B0F8 moved back 24 bytes. Only their expected input offsets changed. All four padded functions and their relocations stayed identical.

## Verification

- Run `python3 scripts/verify-actor-part-bursts.py` after building. This checks all 891 compiler words and 122 ordered relocations against the padded object, every literal against the linked ELF and US reference, and all three linked functions against retail. The 60-byte packet and helper arguments passed for all 256 channel values in MIPS and SDK32 at -O0, -O2 and -O3.
- The private dispatcher harnesses from Notes 3891 and 3892 reproduced 46,136 and 68,585 trace words across 512 cases. The native fixtures agreed at all three optimization levels and rejected both mutations per routine. Helpers were controlled. No gameplay test was run.
- Tools commit `bbd29139` restores the shared ground type and query declaration to the older actor burst test fixture. The 1,344-case regression and both relocation tests passed.
- Five compiler invocations rebuilt the owner. Only game_161520.c.o changed out of 1,475 objects. ELF differences were confined to symbol and string tables with unchanged symbol identities. The map, progress files and 189,088 protected bytes stayed unchanged. All 5,915 linked functions and the complete 67,108,864-byte US ROM matched. SHA-1 was `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

There are 96,959 guards across 1,644 functions and 136 assembly functions remain.
