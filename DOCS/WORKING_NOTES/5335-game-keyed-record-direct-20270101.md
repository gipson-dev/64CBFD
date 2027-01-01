# Direct match for keyed resource lookup

[findOrClaimResourceRecord](../../conker/src/game/generated_49D30.c#L2265)
(`func_150234A4`) initializes the cursor before the end pointer.
The two independent addresses share one source line because splitting
them across lines changes IDO scheduling under the production profile.
The two high-half loads at +0x0C and +0x10 now match directly.

[The verifier](../../scripts/verify-keyed-resource-record.py) requires
zero guards, all 78 words and 13 relocation sites. The guest harness
ran 3,986 cases covering 77 words. The increment at +0xCC is unreachable.
Connection checks covered 72 reset cases and 180 cases for the caller
slice at 0x15024720 through 0x15024753. The rest of the caller is outside
this test. Each native build at -O0, -O2 and -O3 passed 88,000 cases
and six mutation controls.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
