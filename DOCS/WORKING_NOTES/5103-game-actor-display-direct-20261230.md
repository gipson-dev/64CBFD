# Game actor display pass direct match

[renderActorDisplayListPass](../../conker/src/game/generated_58F80.c#L58)
(`func_1502BAD0`) scans 25 actor slots and chooses a renderer after the
filter callback. [Note 1005](1005-game-actor-display-list-scan-match-and-live-callback-state-20261005.md)
describes the callback and the need to reload the actor state.

Giving states 1 and 7 signed-byte locals alongside the sprite state
and adding a folded jump after the generic renderer's slot-zero path
recovers the constant registers and branch operand order. Without the
jump the same typed locals still leave nine word differences. IDO
now emits all 173 words with 20 relocation sites and a 72-byte frame.

Run `python3 -B scripts/verify-actor-display-scan.py`. The verifier
requires raw and fitted bytes and relocations to agree, checks for
zero ledger entries and compares the bound raw words to retail.
It checks three caller sites, both renderers, 4,868 guest cases per
body and 194,123 native cases. The tests exercise state changes during
callbacks, signed views, sparse slots and redirected display lists.

The other 37 routines retained their raw bytes and bindings. The
separate -Wo,-nordstore build of func_1502EEF4 also passed comparison.
Private and production links reproduced the baseline ELF. All 1,475
object hashes remained unchanged. The linked recount found 5,919
matches with zero drift. The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
