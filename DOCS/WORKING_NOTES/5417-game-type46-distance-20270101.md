# Type 46 distance update

[updateType46Distance](../../conker/src/game/generated_F2820.c#L98)
(func_150C5568) snapshots the point differences before its optional
callback. When the record survives, the updater recomputes its distance
only if one of the differences changed.

[Note 5416](5416-ido-pass-screen-20270101.md) identified the IDO assembler
option -Wab,-nosymregs. The Makefile selects this paired object only
for the updater. All neighbors stay on the primary profile. The C body
is unchanged. The new profile schedules the selector sentinel before the
active check and emits 76 of 79 words directly. Three C.EQ.S operand
swaps remain at +0xD0, +0xE4 and +0xF4.

## Verification

- [The verifier](../../scripts/verify-type46-distance.py) checks the
  raw profile, all four bindings, operand swaps, linked retail slot and
  isolated native name. Run it under WSL with the built US checkout.
- The type 46 fixture compared the new raw, fitted and retail code over
  1,416 guest cases reaching all 79 words, 72 alias cases, 72 dispatcher
  cases and 288 connected-helper cases. Nine GNU links covered 180 rebase
  cases. Retail and fitted states matched at 988 injected access cuts.
  These tests do not establish raw fault timing or hardware NaN behavior.
- SDK32 builds passed 2,430 cases per profile at -O0, -O2 and -O3.
  Ten compiled mutations were detected.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5427-private.
