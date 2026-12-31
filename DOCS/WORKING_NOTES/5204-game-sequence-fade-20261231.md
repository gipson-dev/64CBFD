# Game sequence fades - 2026-12-31

[handleFinalSequenceEvent](../../conker/src/game/generated_50D80.c#L2980)
(func_15029BB8) now emits 810 of 826 words directly, up from 752.
The normal and seek paths compute a Boolean from the color mode before
the palette call, then reread the mode to update D_800C3C8A. An IDO-only
label separates the seek state store from the return. All 59 relocation
sites match directly. The 16 remaining guards are confined to animation
register allocation and the order of two loads in words 409 through 473.

Tools commit 7c25912c checks the direct prefix and suffix and verifies
the binding table against the fitted object. The two retail call sites
at ROM offsets 0x57EF8 and 0x57F84 passed. Guest replay compared 1,440
cases and covered 811 instruction addresses and 23 modeled helpers.
Native replay passed at -O0 and -O2. All seven native mutations failed
as expected, including inverted fade flags on both paths and an inverted
state store. Gameplay and hardware were not tested.

The other ten functions stayed unchanged across three compiler profiles.
Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 65,974 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
