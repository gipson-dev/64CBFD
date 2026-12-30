# Game motion and EEPROM direct matches

## Motion effect callback

[emitMotionGatedEffects](../../conker/src/game_EF410.c#L555) is
`func_150C2C00`. IDO folds the jump before the accumulator decrement
and now keeps the owner in s3 and the motion pointer in s2. This removes
the nine remaining guards from [Note 4345](4345-game-motion-effect-guard-reduction-20261226.md).
All 243 words and 58 relocation sites match with the 232-byte frame intact.

The [pool check](../../tools/check_motion_effect_150c2c00_pool.py) accepts
the new body only under `--direct`. The previous and current schedules
each failed the other's fingerprint. The 80 literal bytes and relocation
manifest stay fixed. The [motion verifier](../../scripts/verify-game-motion-effect-guards.py)
rejects changed code, literals and relocations. It requires an empty ledger
for this function and checks raw, fitted, ELF and retail bytes directly.

The guest suite covered 864 finite cases per stream, eight alias cases,
146 exceptional cases across retail and fitted code, 481 memory access
prefixes and 576 dispatcher cases. Native SDK32 passed 864 cases and
eight negative controls per profile at -O0, -O2 and -O3. The native
results do not cover exceptional inputs or aliasing.

## EEPROM page reader

[readEepromSavePage](../../conker/src/game_33990.c#L65) is
`func_15006590`. IDO folds the jump after the page read and keeps
the checksum in v0. The four substitutions at words 51, 58, 59 and 62
are gone. All 407 words and 60 relocation sites match.

The [reader verifier](../../scripts/verify-eeprom-reader.py) requires
raw and fitted object equality and checks the linked function and caller.
It ran 40 caller cases per stream, 40 native cases per optimization
profile and three mutation checks. All data was synthetic.

## Build evidence

The other 17 functions in each unit retained their raw words and relative
relocations. Both padded objects and the private combined ELF matched the
baseline. Focused Make preserved all 1,475 object hashes, ELF, map, binary
and progress CSV. All 5,919 converted functions remain byte-exact.
The complete 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port has separate generated code. No port or Release edits.
