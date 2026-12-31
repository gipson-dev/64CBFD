# Game record resource activation

[func_15113C88](../../conker/src/game/generated_13D350.c#L1228) now compiles
directly to all 115 retail words and relocations. Its native alias is
`updateRecordResources`. It creates missing resources for eligible records
and releases existing resources when a player or session gate blocks them.

[Note 2823](2823-game-record-resource-activation-match-20261202.md) describes
the earlier 116-word version. Address operand order now matches the two
indexed additions. A single-pass block groups the short-circuit rejection
tests so IDO shares the false path. The player loop still runs first, and
the session callback remains conditional. This removes 18 substitutions
and one omission. No other function in the object changed.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-resource-activation.py` in WSL.
The verifier compiles the live source using the Makefile flags, compares
raw and fitted bytes and relocations, and binds the raw words against the
linked ELF. The independent lifecycle model covers 2,876 cases per image
and per SDK32 profile (-O0, -O2, -O3), including callback mutations and
table aliases. The guest checks include 16 caller runs and 338 fault
prefixes. These checks cover modeled behavior, not hardware execution.

The production Make rebuild preserved all 1,475 object hashes, the ELF,
map, binary and progress CSV. The linked count remains 5,919/5,919 with
zero address drift. The US ROM SHA-1 remains
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. Debugger has 181 direct
C matches and one retained assembly routine. Init has 49 guarded functions.
