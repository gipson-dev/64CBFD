# Environment color scan

[collectEnvironmentColors](../../conker/src/game/generated_3FC60.c#L146)
(`func_15012ED8`) scans command pairs through G_ENDDL. It saves the
command index and RGB channels for each G_SETENVCOLOR. The blue byte now
uses an explicit mask after shifting the captured payload by eight bits.
The mask preserves the unsigned byte store. IDO chooses the retail register
for that store at word 35. Seven of 46 words now match directly.

Only the scanner changed in the compact object. The existing register and
scheduling proof accepts both compact hashes with the same relocation map.
The padded object and linked slot at US ROM offset 0x40388 stayed identical.
The caller in `func_150127B0` still uses the scan for its side effects.

Run `python3 -B scripts/verify-environment-colors.py` with tools revision
`4e58a3ba` after the US build. The replay covers all 46 instructions, all
opcodes and unsigned slot values, and overlapping input and output memory.
All 7,936 guest cases agreed, including 307 missing-end faults. The native
harness passed 65,537 cases per profile at -O0, -O2 and -O3 and rejected
eight mutations. No hardware or gameplay testing was performed.

All 1,475 production object hashes stayed fixed, as did the ELF, map, linked
binary and progress file. The recount returned 5,919/5,919 exact with zero
drift. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
