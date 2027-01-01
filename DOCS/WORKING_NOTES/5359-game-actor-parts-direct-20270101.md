# Direct actor-part burst matches

The [guard family report](5357-repeated-guard-patterns-20270101.md) paired
the default and four-part effects. The same change also matched the other
two effects in [Note 4931](4931-game-actor-part-pools-20261229.md).

| Function | Native name | Words | Guards removed | Caller site |
| --- | --- | ---: | ---: | --- |
| [func_15139D74](../../conker/src/game/translation_units/default_part_burst.c#L13) | emitDefaultActorParts | 310 | 28 | 0x15138E78 |
| [func_1513A6E0](../../conker/src/game/translation_units/four_part_burst.c#L13) | emitFourActorParts | 310 | 28 | 0x15138D7C |
| [func_1513ABB8](../../conker/src/game/translation_units/paired_part_burst.c#L14) | emitPairedActorParts | 320 | 22 | 0x15138E58 |
| [func_1513B0F8](../../conker/src/game/translation_units/two_part_burst.c#L14) | emitTwoActorParts | 311 | 9 | 0x15138D44 |

The first loop now skips an inactive mask bit with `continue`. The loop
still advances both the part index and bit. Selected parts keep the same
spawn order, and only successful allocations receive the tag. This source
shape gives IDO the retail saved registers and prologue order. Each frame
is 464 bytes. All four have 35 ordered bindings and six pool coefficients.
The final slot keeps three alignment words.

## Verification

Run `python3 -B scripts/verify-actor-part-bursts.py` in WSL. The
[verifier](../../scripts/verify-actor-part-bursts.py) now requires exact
raw text, ordered references and zero ledger entries for all seven units.
The Makefile no longer permits fixed literal patches for these four bodies.

Private replay used the Note 4931 harnesses with the current sources and
objects in conker/build/asm-5364-private. Each ran 256 cases through the
retail dispatcher on retail, raw and fitted code. All traces matched the
previous expected files (32,685, 42,401, 21,736 and 21,793 words). Native
32-bit checks at -O0, -O2 and -O3 each matched those traces and rejected
two controls per routine. Helpers were modeled. Live rendering was not tested.

The fitted object, private ELF and code image matched the baseline. Targeted
production Make preserved 1,475 object hashes, ELF, map, code image and
progress. All 5,919 converted functions match. The full US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 60,597 guard rows across 714 functions. Overall 66,943 rows remain
across 758 functions. Guard-free C reaches 5,161 of 5,919 (87.19%).
