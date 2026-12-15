# 3070. Paired actor orientation

2026-12-15 · Game · `func_1503A830` · 950 words

[generated_64120.c](../../conker/src/game/generated_64120.c) now updates
two yaw and pitch pairs. The 3,800-byte slot at `0x1503A830` matches
ROM `0x67CE0` through `0x68BB8` exclusive. In
[generated_58F80.c](../../conker/src/game/generated_58F80.c),
`func_1502BD84` passes the actor at `0x1502BE3C`. It consumes no result.
The corrected interface is `void func_1503A830(u8 *)`.

## Recovered behavior

The actor type selects a matrix and determines whether to run the
[orientation target query](3069-game-orientation-target-query-match-20261215.md).
Timed modes can oscillate the channels, use a random phase, track a linked
actor or an attachment, or supply signed angle offsets. The routine treats
a target as missing only when all three coordinates equal -99999.
It projects the relative point onto the matrix axes, computes the two
angles and converts them to degrees. An active pair record can override
both sets of angles before the per-type limits and per-frame approach.

The C mirrors the primary pair before clamping. This keeps the secondary
inputs defined on paths where only the primary pair exists. Retail clamps
both pairs first and overwrites the secondary values when mirroring.
Both use the same limits for each side. On independent paths, modes 5 and
6 supply both pairs, as does a successful record lookup. The guard rows
restore the retail order, including its reads of private stack slots.
The native tests cover finite inputs. They do not establish equal FPU
exceptions for arbitrary scratch data.

## Compiler and object evidence

IDO 5.3 at the existing O2/g3 profile emits 950 words, a 248-byte frame,
11 calls and the correct 31 switch destinations. The four literal words
following the jump table also agree. The direct relocated comparison
matches 478 words. The [guard ledger](../../conker/retail_word_patches.us.csv)
adds 478 checked rows, leaving 472 compiler words untouched. These counts
overlap because some words need a relocation change even when the linked
instruction already agrees. No instruction is inserted or omitted.

The rows bind the table and literals, rename temporary registers, share
vector address calculations, realign private spills and schedule the
timer check, mode branches, scaling and mirror copy. Independent assembly
of the retail labels, using the vector base plus component addends, gives
the same object payload and all 69 relocations. Five GNU linker placements
agree. Both padding routes preserve the other 18 functions. Mutating each
expected instruction and each expected relocation separately produced
956 stale-input rejections.

## Tests and image

The [orientation regression](../../tools/tests/test_game_actor_orientation.py)
checks the compact compiler output against retail MIPS before guard
application, the padded object, jump table and literal pool, and a 32-bit
native replay. The [caller regression](../../tools/tests/test_game_actor_update_dispatch_match.py)
also checks the actor pointer cast and declaration.

Private qualification covered 4,096 controlled cases, 64 directed cases
and 1,024 caller windows. Native runs passed 2,048 cases at each of O0
and O2 with undefined-behavior traps. A separate 4,096-case linked replay
used the eight direct and four transitive helper bodies. The earlier caller
preparation remained simulated. The compact code has some differences in
read order. The scheduled object matched the complete observed non-stack
access sequence and final memory including the stack. These are software
checks. No gameplay or hardware run is implied.

The ordinary Make image matched both the independent substitution link and
the complete prediction without exclusions. All 1,454 other objects,
5,947 other named functions and 189,088 protected bytes in 720 owners
were unchanged. Conversion rows stayed fixed. The image changed by 2,929
code bytes, 44 symbol-table bytes and 51 string-table bytes. Six symbols
changed order. The file length stayed fixed. Seven negative controls
rejected undeclared changes. Production ELF SHA-256 is
`548581e027cdb037070c4212cfa70c45af3eb3020341f9c302e5b44cce6fbcfc`.

The installed recount is **5,032 / 5,527 (91.04%)** overall and
**4,359 / 4,854 (89.80%)** in Game, with zero address drift. Init and
Debugger remain fully matched among converted functions. Another 219
matches bring the current denominator to 95%.

The sampled host output still contains a placeholder. Its active build
provenance is unconfirmed. The host, Release and saves remain untouched.

## Next

Inspect the 90-word `func_150A6360` in `generated_D3040.c` from the
byte-exact caller `func_15035714`. The slot has no direct JAL dependencies.
