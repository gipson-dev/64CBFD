# Game payload callback - 2026-12-28

[updateActorPayloadCallbacks](../../conker/src/game/generated_175250.c#L82)
(func_15147EB8) now matches all 97 words and six relocation sites directly.
The function uses IDO 5.3 with -O2 -g3 and -Wo,-nordstore. The paired
object supplies only this function. The original profile still supplies
the ten neighboring definitions.

The two checks read their selectors from the captured payload. A callback
may change the next selector. On success the signed timer can reduce
alpha, while a failed check selects the third callback. Both paths reload
the record table from the actor before copying or clearing its position.
Indexing 20-byte records with the signed cursor recovers the address add.
Writing the scale first in the product recovers the multiply operand order.
The comparison against zero keeps the result live across the third call.
The original 48-byte frame and return sequence now need no word patches.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-payload-callbacks.py` from the
repository root with the build dependencies available. This reuses the
historical behavior tests with the current source, paired object, linked
ELF and US reference. The native 32-bit run covers 328,448 cases. The MIPS
tests cover 10,216 boundary and mutation cases, 72 calls through the timer
updater and table entry at 0x8008A204, 56 alias cases and 151 missing-byte
pairs. These are controlled tests, with gameplay and hardware untested.

Independent and production links reproduced the previous ELF. The complete
Make plan changed only for generated_175250. All 1,475 object hashes,
20,292 symbols, map, binary and progress CSV stayed identical. The native
name check verified 828 symbols. All 5,919 linked functions match with zero
drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified
against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
