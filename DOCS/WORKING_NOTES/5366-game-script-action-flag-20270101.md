# Game script action flag clear

The statement-boundary screen covered 68 routines with 9?16 edits.
65 reproduced the control difference count. Three were inconclusive.
Only func_1509F850 improved. An IDO-only label before the command 1
flag clear keeps the zero return inside that path. The final C uses no
extra jump. Offsets 0xC4, 0xC8, 0xCC and 0xD4 now compile directly.

The 367-word function still needs one reset address operand-order edit
and six register edits. Reversing the pointer addition in C had no effect.
Guard-free C remains 5,162 / 5,919 (87.21%). Game now has 60,571 guard
rows. The US ledger has 66,917 rows including 64,176 modifying rows.

The script action and query suites passed on the candidate and installed
source. Action coverage includes 1,600 guest cases and seven native cases
at -O0, -O2 and -O3 with modeled helpers. Gameplay was not exercised.
The private object, ELF and code image were identical to production.
Production Make preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match. The 67,108,864-byte US ROM
retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
Private evidence is in conker/build/asm-5371-private.
