# Actor trail motion matches directly - 2027-01-02

[func_151D792C](../../conker/src/game/generated_204660.c#L328) now has
the native name updateActorTrailMotion. The cursor walks backward from
the next free slot and reloads the tail after each vertical motion update.
The final copy uses the live tail position when the count is positive.

The loop in func_150D8E4C suggested limiting the cursor's lifetime.
That change and a direct position copy left one reversed addition.
A 28-byte record with a position and scalar vertical velocity put both
operands in retail order. The last 12 bytes remain opaque here.

All 67 IDO words matched without the 13 former guard rows. The three
relocation sites, 22 other raw bodies and literal pool were checked
against the fitted object or the previous compilation. The complete
fitted object, private link and production ELF and binary matched the
baseline. Map differences were limited to private paths. All 1,502
tracked object hashes were unchanged.

Run `python3 -B scripts/verify-ring-update-direct.py` after building.
The linked guest and native32 checks passed with 2,743 guest cases,
157 fault cases, 404,131 native executions and 512 connected cases.
The connected test uses the retail dispatcher with a bounded release
hook. Guest alias and fault cases do not establish portable C behavior
for invalid pointers.

All 5,919 linked functions matched. The 67,108,864-byte US ROM matched
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Debugger and the
132 retained assembly functions were unchanged.
