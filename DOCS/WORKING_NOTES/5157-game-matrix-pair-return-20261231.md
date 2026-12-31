# Game recursive matrix pair return

[resolveNodeMatrixPair](../../conker/src/game/generated_5D2C0.c#L670)
(`func_15031070`) advances the primary matrix by the node offset after
resolving its parent. Giving this success path a separate exit lets IDO
store the advanced pointer before branching and return one in the delay
slot. The raw function still has 84 words in an 85-word retail slot.

The [previous recipe](2002-game-matrix-pair-resolver-guarded-match-20261102.md)
omitted the early success assignment, replaced two words and inserted
the delay-slot assignment. All three rows are gone. Six rows remain for
the lookup key register and branch offsets. The only insertion is the
move from v0 to a1 before lookup. Five words are replaced and none omitted.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-matrix-pair.py` in WSL.
The verifier checks the live raw object, the six ledger entries, moved
relocations, the fitted object and the complete linked and retail slot.
The wrapper replay uses the production IDO flags for SDK anonymous unions.

- 640 route cases covered bounded recursion. The guest model also checked
  2,592 output aliases, 32 connected lookup cases and 96 argument mutations.
- The native 32-bit test exercised 2,304 valid cases and three early exits
  with a modeled lookup.
- The compiled and retail wrapper tests ran 2,592 times across 648 cases,
  including 72 recursive cases. These checks cover the exercised paths
  and do not establish full helper coverage.

The private object matched production. The production build preserved all
1,475 object hashes, ELF, map, binary and progress CSV. The linked recount
stayed at 5,919/5,919 with zero drift. The US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
