# Game effect dispatcher direct match

[dispatchPooledEffect](../../conker/src/game/generated_1B0740.c#L31)
(`func_15183290`) searches four slots and dispatches the selected effect.
Applying the 0x3D0 field offset before the unsigned view stride keeps the
same address while recovering IDO's temporary register order. The raw
object now matches all 392 words and 51 relocation sites. The 104-byte
frame and all 12 switch destinations match retail.

The [record-state caller](../../conker/src/game/generated_CDE80.c#L643)
previously declared the fourth parameter as u8. The definition takes
s32. The caller now narrows the masked property explicitly before
passing it as a word. This preserves the original value and all 69 caller
words. Both compiler profiles retained the bytes and bindings of all
28 routines in the caller file. All eight other routines in the effect
file also retained their bytes and bindings.

Run [verify-pooled-effect-dispatch.py](../../scripts/verify-pooled-effect-dispatch.py)
and [verify-record-state-dispatch.py](../../scripts/verify-record-state-dispatch.py)
with Python 3 from the repository root. The effect verifier uses the
live C bodies, US assembly and linked ELF. Guest tests cover all 392 words
in 1,216 cases, 493 memory access boundaries, 12 conversion boundaries,
72 original caller cases and 24 cases with the original predicate.
Native checks cover 394 dispatcher cases and 4,210 caller cases at each
of -O0, -O2 and -O3. Three dispatcher mutations were rejected.

Private and production links reproduced the baseline ELF. All 1,475
object hashes remained unchanged. All 5,919 converted functions match
with zero drift. The complete 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
