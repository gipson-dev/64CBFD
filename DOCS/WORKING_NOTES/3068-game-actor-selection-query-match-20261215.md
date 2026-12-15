# 3068. Actor selection query

2026-12-15 · Game · `func_150380C0` · 234 words

The zero-return placeholder in [generated_64120.c](../../conker/src/game/generated_64120.c)
now implements the fallback query called by `func_1503B708`. The routine
occupies ROM `0x65570` through `0x65918` exclusive. It has a 128-byte
frame, 15 relocations and no trailing alignment words.

## Selection rules

The query checks two flag bytes at `D_800C35EA`. A value of one in
either byte returns zero and writes -99999 to all three coordinates.
Otherwise the routine searches slots 0 through 24. It skips inactive
actors, the calling slot, type 255, linked actors and candidates excluded
by the type and mode tests.

Distance is the sum of squared X, Z and Y differences in that order.
A designated slot can receive a distance of zero in states 1 and 12.
The preferred type bypasses both distance comparisons. The matrix
query still has to succeed. A successful preferred candidate stops the
scan. Other successes tighten the distance bound.

The signed coordinate inputs come from offsets `0x1A4`, `0x1AA` and
`0x1A8`. The return value is the selected actor's byte at `0x13B` plus
one. It can differ from the slot number. The SDK still labels some of
these fields as padding, so their broader meanings remain open.

## Compiler and caller evidence

IDO 5.3 emits 230 of 234 words directly. Four expected-word checks
move the store and reload of the next index from `sp+0x40` to `sp+0x44`
and the actor pointer from `sp+0x4C` to `sp+0x50`. No other load or
store uses those slots. No instructions are added or omitted. All
56,612 earlier patch rows are preserved, bringing the total to 56,616.

Removing the typed call casts in the wrapper changed the neighboring
object code. Keeping them preserved the existing direct call bindings.
The first byte test in `func_15036CE8` now explicitly uses index zero.
The declaration of `allocate_memory` follows its signed word return
in `init_3C40.c`. An explicit address conversion in `func_15036C70`
clears IDO warning 712. All 18 neighbors match their previous raw and
padded forms.

Both padders and an independently assembled retail body agree. All
20 links across five layouts passed. Each of 15 relocation controls
and eight stale-guard controls detected the intended error. The SDK
and native builds passed 22 layout checks and rejected 56 incompatible
variants in total.

## Behavioral checks

The five tests in `tools/tests/test_game_actor_selection_query.py`
passed before and after installation in both the embedded tools and
the isolated overlay. Each run compared 256 fixtures against an independent
selection model using both raw and retail guest instructions. Native
32-bit builds ran the same fixtures with undefined-behavior checks at
`-O0` and `-O2`. Another 64 wrapper cases and four mutations checked the
caller interface and observable writes. The guest reached 232 instructions.
Branch-likely paths bypass duplicate loads at indices 79 and 93.

A separate integrated run used the exact wrapper, primary query, fallback
and matrix provider. The 256 wrapper cases exercised 225 calls with the
matrix bypass set and produced 155 selections. A further 64 cases used
the original call sequence at `0x15037C68` from `func_150379DC`. Its 229
matrix queries exercised the null block path. This caller still has an
unmatched C body. Full geometric acceptance remains separate.

Both shared tools checks passed. Fresh hashes covered 11,340 unchanged
Python and JSON files. Previously verified broader suites were reused.
The separate tools checkout remained untouched.

## Image and progress

Production rebuilt one owner. Its ELF matches the private build, the
independent substitution link and the full predicted image. The 761
changed bytes comprise 720 code bytes, 20 symbol-table bytes and 21
string-table bytes. The target size grew from 12 to 936 bytes and six
symbols changed order. All 1,454 other objects, 5,947 other named
functions, conversion rows and 189,088 protected bytes across 720 owners
are unchanged. All seven image controls passed. The subsequent dry run
scheduled zero compiles.

| Section | Exact | Address drift | Different |
| --- | --- | --- | --- |
| Total | 5,030 / 5,527 (91.01%) | 0 | 497 |
| Game | 4,357 / 4,854 (89.76%) | 0 | 497 |
| Init | 492 / 492 (100.00%) | 0 | 0 |
| Debugger | 181 / 181 (100.00%) | 0 | 0 |

Another 221 matches reach 5,251, the first whole-function count at 95%.

- Production ELF SHA-256 `2529dbe90d25d5897828e8a102a1194d0474d9ff913deb60031aaa82b736c2f5`
- Private qualification archive SHA-256 `beba882979b7d1f6e2955b333f338b40f2039804ba57e301f57334b542b5c6a6`

The sampled PC-port draw-root output has empty definitions for the
target, both callers and the matrix helper. Active host build provenance
is unverified. No host files, Release artifacts or saves changed.

## Next investigation

Recover `func_150379DC` in this owner. Its 441-word slot contains
420 differences. All ten direct calls now reach exact providers.
Start with the typed call in `func_15036CE8`. The second caller,
`func_1503A830`, remains a separate placeholder.
