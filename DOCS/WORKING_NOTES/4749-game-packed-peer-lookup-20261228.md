# Game packed peer lookup - 2026-12-28

[findPackedPeer](../../conker/src/game/generated_B3020.c#L4132)
(func_1508ECC0, ROM 0xBC170 to 0xBC26C exclusive) searches the first
24-byte row containing the packed key. A second entry may have the same
group as the key. Only its index must differ. Addition can carry into the
high nibble before narrowing. If this row has no peer the result is -1.

## Argument handling

The first two parameters now have unsigned halfword types. Local copies
keep the calculation on their low 16 bits while IDO stores the three full
incoming words in the original argument homes. Both compiler profiles
emit the 63-word routine with its eight-byte frame and four bindings.
This removes all 60 ledger rows including the three insertions described
in Note 1585. No Makefile, assembly, helper or compiler changes were needed.

No other C definition, declaration or direct use was found in the source
or headers. The aligned US image census found neither a direct JAL nor
the entry address. Indirect calls remain possible. The caller tests are
synthetic and do not establish gameplay coverage.

## Verification

Run python3 -B scripts/verify-packed-peer-lookup.py in WSL after building.

- 1,828 guest cases at two stack alignments, 92 fault cut pairs, two
  argument-home aliases and 46 synthetic caller pairs passed. GNU linked
  three placements and executed 486 mapped cases.
- Native 32-bit checks passed 1,828 fixtures and 196,608 halfword sweep
  calls per positive build at -O0, -O2 and sanitized -O2. Four mutations
  failed as expected. Native naming verified 822 symbols.
- Only this routine changed among 70 raw functions in each profile.
  Independent fitting and linking reproduced the previous object and ELF.
  Production preserved all 1,475 object hashes, 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
