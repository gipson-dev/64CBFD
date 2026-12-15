# 3069. Orientation target query

2026-12-15 · Game · `func_150379DC` · 441 words

The zero-return placeholder in [generated_64120.c](../../conker/src/game/generated_64120.c)
now resolves an orientation target. All 441 words in ROM `0x64E8C` through
`0x65570` exclusive match after guarded scheduling. The 336-byte frame and all
ten call destinations come from C. The function has no alignment tail.

## How the query selects a point

The function initializes both the output vector and `D_800C3FD0` to -99999.
Either disable byte can stop the search. A descriptor override, the primary
query and the slot-zero attachment path can each supply a point before the
normal search. The attachment can provide coordinates directly or through
the matrix translation helper.

The actor query establishes the initial result. Its distance must change
from 1,600,000,000 to qualify for a later action. The circular table scan
starts at the cached record and wraps once. It truncates the actor's X to a
signed halfword, checks open X bounds and compares squared distances before
adding 50 to Y for the angle test. Only accepted records update the cursor.

Two lists of category heads follow. Each table uses categories 10, 21, 22, 23,
19, 20, 25 and 72 in that order. The last two use the position at offset
`0x38` when the halfword at `0x66` is zero. Other categories use `0x98`.
A closer accepted list point suppresses the actor or record action. Otherwise
the one-based value is decremented before the final call. The meaning of the
signed record action beyond this interface remains open.

## Compiler and relocation checks

IDO 5.3 emits 436 words with 38 bindings. Of those words, 286 pass without
a guard row. The 150 new checked rows include five insertions and no
omissions. They retain the C query and its branch conditions. The inserted
words split the primary return delay, rematerialize a cursor load, fill the
disabled-arm delay and restore the second action's shared return sequence.
Other changes cover closed register lifetimes, address materialization, the
table spill, argument order and branch displacements. The resulting object
has 46 bindings. All 56,616 prior rows remain intact for 56,766 total.

The schedule was derived from the compact object, then compared to a
separately assembled retail function. Both padders agree. All 18 other raw
and padded functions, their bindings and the owner pools stayed fixed.
All 300 stale word and relocation controls were rejected. Twenty GNU links
across five layouts and 46 relocation controls passed.

Both callers ignore the result. The typed view in `func_15036CE8` now
returns void and retains the same call instruction. Its installed window
and the retail-only window in `func_1503A830` passed 64 cases each. The
second caller still differs from retail.

## Verification

[The focused tests](../../tools/tests/test_game_orientation_target_query.py)
compare a coordinate model with raw and retail MIPS across 512 scenarios.
Helper responses in those tests are simulated. The tests visited 439 of
441 retail instruction positions. Words 72 and 330 follow unconditional
branches and their delay slots. Six mutations changed observable results.
The same scenarios passed native 32-bit builds at both optimization levels
with undefined behavior checks. IDO and the native compiler accepted 27 ABI
and layout checks and rejected 66 negative cases in total.

A separate 256-case linked run executed the actual primary query 256 times,
the fallback 64 times and the matrix check 253 times with a null basis.
Five focused tests passed before and after installation in each tools
namespace. An isolated copy preserved the separate tools checkout. Shared
checks passed and 11,341 prior Python and JSON files were verified by hash.
Unchanged broad suites were reused.

The normal production build compiled the owner once and matched the
independent full-image prediction with zero exclusions. All 1,454 other
objects, 5,947 other named functions, 189,088 protected bytes across 720
owners and all conversion rows stayed fixed. The 1507 changed bytes
comprise 1372 code bytes and 135 metadata bytes. Twenty symbol
entries changed order. The ELF size stayed fixed.

- Production ELF SHA-256 `f31a247ac1078f03eac8965124654e5c5249c3eace24de800122412a25d9a26a`
- Private evidence archive SHA-256 `72a8a4aab800fab08945651b28d0854506e31dbf7cd5252a25a8b9815cdba50a`

Production now measures **5,031 / 5,527 (91.03%)** overall and **4,358 / 4,854
(89.78%)** in Game. Init and Debugger remain exact. There is zero address
drift and 496 Game functions still differ. Another 220 matches reach 95%.

The sampled host output still has empty stubs. Its active build provenance
is unconfirmed. No host, Release or save changes were made, and these checks
do not establish gameplay behavior.

## Next

Inspect the 950-word `func_1503A830` from `func_1502BD84`. The caller and
all eleven outbound call sites have matching targets. The smaller
`func_15036F34` still depends on the unmatched `func_15038620`.
