# Directional emitter

[emitDirectionalEffectFromCallbacks](../../conker/src/game/generated_113D60.c#L259)
(`func_150E68B0`) emits all 181 words directly. The X difference is
captured while writing the direction vector. If X equals zero, the
same float local holds Z for the second comparison. All three vector
components are still computed before the early return. The factory
result replaces the unused incoming record pointer. The caller's
argument and its pointed-to data are unchanged by this assignment.

Only raw words 79 and 86 changed. Both floating comparisons now use
the original operand order. The 168-byte frame, 24 relocations and
24 neighboring functions are unchanged. The fitted object, private
ELF and linked binary matched baseline. The map matched after path
normalization. Production retained all 1,502 tracked object hashes.

[The verifier](../../scripts/verify-directional-emitter.py) checks
that no guards remain, binds the Make compiler output and compares
the emitter and 110-word dispatcher with the US image. Separate runs
of the directional callback test fixtures exercised all 181 words
in 1,224 guest cases and ran 2,016 cases through func_150A25D4.
The native 32-bit harness passed 967 cases at each of -O0, -O2 and
-O3. Providers, random draws and allocation were modeled. Live
gameplay and hardware floating-point exceptions were outside the tests.

Game reaches 4,593 direct matches. Overall 5,228 functions now match
directly, leaving 691 guarded functions and 64,815 guard rows.
