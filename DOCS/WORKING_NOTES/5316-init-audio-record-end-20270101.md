# Init audio record end relocation

[cleanAndDispatchAudioRecords](../../conker/src/init_B1B0.c#L1514)
(`func_1000E17C`) uses the retail end symbol D_80041E58 for the first
pass under IDO. The other two address lifetimes remain independent.
Native builds still use the one-past pointer for the twelve-element pool.

The raw owner text and function layout stayed identical. Only the first
end-address relocation pair changed. At +0x2C the high half now binds
directly. At +0x34 the low half still needs a scheduling correction.
Of 94 words, 74 now need no guard. Sixteen rows change instructions
and four change relocations alone. This removes one modifying guard.

The [verifier](../../scripts/verify-init-audio-record-cleanup.py)
checks both bindings and the two retail caller sites. Each stream passed
120 guest cases covering all 94 words. Native tests exercised 16 flag
combinations and three negative controls at -O0, -O2 and -O3.
No hardware test was run.

Production Make preserved all 1,475 object hashes, ELF, binary, map and
progress CSV. Guard counts, native names, Debugger floating-point checks
and assembly retention passed. The 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
