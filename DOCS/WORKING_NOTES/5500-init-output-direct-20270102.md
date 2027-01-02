# Init formatted output - 2027-01-02

The opcode search in Note 5499 identified the Debugger parser
`func_16001BB4` as a reference for `func_100020D0` (emitInitFormattedOutput).
The Init parser uses a 32-bit writer state and a word cursor. The caller
`func_10002088` starts a variable argument list and passes the byte sink
`func_10002070`. The writer receives the final NUL and a failed write
returns only the number of bytes previously accepted.

Raw IDO matches all 402 words and 14 relocation sites with a 224-byte
frame. The other three raw functions in init_2070 stayed identical.
Removing 266 guard rows preserved the fitted object and private link.
The production check covers 1,454 linked objects and 48 retained objects,
the ELF, map, binary and progress CSV.

Run `python3 -B scripts/verify-init-formatted-output.py` in the verification
environment. The guest exercises the retail conversion helper, literal
runs, character and string fields, negative widths, dynamic precision,
32-byte padding boundaries and failure at each chunk. The SDK32 harness
isolates the parser with a character and string conversion stub. Each
of -O0, -O2 and -O3 replayed 346 cases under UBSan. Numeric conversion
is outside this test's scope.
