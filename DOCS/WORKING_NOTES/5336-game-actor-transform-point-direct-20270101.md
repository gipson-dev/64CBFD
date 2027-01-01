# Direct match for the actor transform point query

[queryActorTransformPoint](../../conker/src/game/generated_1FA770.c#L1128)
(`func_151D10E4`) now passes the checked matrix field directly. The
IDO path casts the O32 address through u32 to place the matrix argument
move in the call delay slot. Native builds retain the full pointer.
Both paths return zero when the matrix is absent.

[The verifier](../../scripts/verify-actor-transform-point.py) checks
all 21 words and three relocation sites without guards, the linked
retail bytes and both call sites. Its 512 guest cases exercise direct
and wrapper calls, both table rows, null and live matrices and fixed
and floating point transforms. Each native build at -O0, -O2 and -O3
passed eight dispatch cases and rejected three mutations. The native
fixture checks arguments and return values using a transform stub.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
