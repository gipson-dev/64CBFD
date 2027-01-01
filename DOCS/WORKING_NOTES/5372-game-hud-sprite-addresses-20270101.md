# Game HUD sprite addresses

In drawHudSprites (func_15090630), putting the first sprite pointer
assignment and do-loop header together lets IDO finish the D_80091840
and D_800D2460 addresses in retail order. Words 48 and 49 now match.
The separate sprite unit retains 195 instructions and 26 relocations.
Only words 89 and 98 still need guards for the floating-point multiply
operand order. The regression now requires those two rows and compares
the raw bound stream to retail with just those operand swaps.

The HUD sprite fixture exercises 324 cases with modeled providers,
including native profiles -O0, -O2 and -O3. No gameplay was exercised.
The private object, ELF and code image matched baseline. Targeted Make
preserved all 1,475 object hashes, ELF, map, code image and progress CSV.
All 5,919 linked functions match. The 67,108,864-byte US ROM retains
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The separate source-line grouping screen for 17?60 edits tested 149
candidates. 127 reproduced the control count and 13 improved in isolation.
The scores compare instruction words with selected literal offsets
normalized. Audit all relocations before counting a result. None of these
13 candidates is credited here.

Game has 60,559 guard rows. The US ledger has 66,822 rows.
Guard-free C remains 5,164 / 5,919 (87.24%).
Private evidence is in conker/build/asm-5377-private.
