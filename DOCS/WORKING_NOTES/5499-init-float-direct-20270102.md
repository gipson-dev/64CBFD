# Init floating-point formatter matches directly

[formatInitFloatingPoint](../../conker/src/init_1420.c#L60) now emits all
296 words and 14 bindings directly. Removed 73 guards. The typed
declaration for layoutInitFloatingPointDigits (func_10001AA8) specifies
the mode byte and two signed halfwords and makes the unused return void.
The layout helper's own code is unchanged. Initializing the buffer pointer
before reading the double and using a simple signed precision test also
removed the IDO-only label. The 216-byte frame matches.

The reference was func_1600288C. Both retail routines have the same 296
operations, but the two images use different data addresses and calls.
Transferring only the initialization and sign test with an unprototyped
helper left a 224-byte frame. The helper prototype alone also fell short.
The Debugger source and build profile are unchanged.

## Verification

The [live check](../../scripts/verify-init-float-formatter.py) requires
zero ledger rows, raw and fitted object equality and exact linked retail
code. It checks the call at 10002BF0 and replays 2,040 inputs per MIPS
stream and native SDK32 profile at -O0, -O2 and -O3. This covers finite
values, signed zeros, infinities and NaN with several modes, precisions
and flags. The native harness adapts the big-endian double classifier.

Both Init compiler profiles preserved all six neighbors. The auxiliary
profile supplies only func_10001420. The private fitted object, linked ELF,
code and normalized map matched baseline. Production Make preserved all
1,454 mapped object hashes plus 48 older incremental paths, ELF, map,
code and progress CSV. All 5,919 linked C slots and the 67,108,864-byte
US ROM matched. SHA-1 was 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Whole-function reference search

Run `python3 -B scripts/rank-opcode-references.py` after linking.
The [post-change ranking](5499-opcode-references-20270102.csv) includes
711 of 714 guarded targets. Compare sequences between half and twice
the target length. Rank up to five guard-free examples by shared
five-operation windows, then compare whole sequences with SequenceMatcher.
The score is twice the matched operations divided by the combined length.
Registers and addresses are ignored. This is a search heuristic, not proof
of equivalence. Nine reference tests passed.

The shorter spans in Note 5498 did not remove the three joint guards or
the two particle guards. Disabling branch targeting disturbed other sites.
A private trial for func_100020D0 matched its 402 words using the
func_16001BB4 structure. It still requires separate qualification.
