# Game object event retarget direct match

[retargetObjectEvent](../../conker/src/game_1FFF60.c#L325)
(`func_151D324C`) handles the release command and the two reference
directions for command 0x2D. It reads the callback selector after the
helper and reference updates. The object type 62 registry still points
to the function at image offset 0x230C1C. See [Note 1752](1752-object-event-retarget-match-20261027.md)
for the original recovery.

A folded jump after the release helper restores the command reload
and selector schedule. Putting the object reference first in the
second equality comparison restores the operand order of the branch
at word 29. IDO now emits all 47 words with the original 24-byte
frame and three relocations. The 18 neighboring routines retain their
raw bytes and bindings. The same 11 IDO warnings remain in the owner.

Run `python3 -B scripts/verify-object-event-retarget.py` after building.
The [verifier](../../scripts/verify-object-event-retarget.py) checks
the guard-free raw object against the fitted object, ELF and retail
bytes. The guest replay passed 7,104 cases across all command bytes
with five alias layouts in the focused matrix. It reached 46 words.
The redundant load at offset 0x70 remains unreachable. The caller
window passed 96 cases, the release helper passed 60 cases and 82
fault prefixes agreed. The native tests passed 9,216 cases per
profile at -O0, -O2 and -O3 and rejected eight control variants.

The private and production links reproduced the baseline ELF. All
1,475 production object hashes, the map, binary and progress CSV
remained unchanged. The linked recount remains 5,919 exact with zero
drift. The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
