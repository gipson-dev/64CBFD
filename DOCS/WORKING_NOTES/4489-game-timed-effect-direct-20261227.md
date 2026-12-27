# Timed effect record from C

[createTimedEffectRecord](../../conker/src/game/generated_DC6B0.c#L205) (func_150AF738) now matches all 22 words directly. The obsolete declaration of func_1515FF74 returned s32 and omitted parameter types. Using the [constructor definition](../../conker/src/game/generated_18D250.c#L78) gives IDO the unsigned byte selector and pointer return type. It emits the original prologue and call delay slot with no guards. All 15 rows from [Note 251](251-game-stack-record-forwarder-match-20260927.md) are gone.

The constructor copies eight bytes at record offset +0xE. The wrapper leaves offsets 3 and 7 untouched. The expiry and dispatch routines following the constructor identify the timer flag, disabled update callback (-1), signed duration and draw callback index. The kind byte remains 2.

## Verification

Run `python3 -B scripts/verify-150c01dc-impact.py` to compare the unpadded 88 bytes and call binding against the rebuilt object and US text. Run `python3 -B scripts/verify-timed-effect.py` with Unicorn for the eight-instruction US caller window at 0x15027804, wrapper and constructor. All 2,560 cases passed across every selector, five signed durations and both allocation outcomes. The test models allocation and memcpy and checks untouched stack bytes. It does not execute the full dispatcher.

The private SDK32 harness passed 5,120 cases per profile at -O0, -O2 and -O3 with a stack-aligned test entrypoint. Wrong duration and selector controls were rejected at each level. No gameplay test was performed. The two existing pointer conversion warnings at func_150B02C0 calls were reproduced on the preceding revision.

The 18-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 87,877 remaining guard rows cover 1,018 Game, 57 Init and one Debugger function.
