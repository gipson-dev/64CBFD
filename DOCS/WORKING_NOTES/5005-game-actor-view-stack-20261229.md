# Game actor view stack

[updateActorViewCamera](../../conker/src/game/generated_14D110.c#L217)
names `func_15120158`, the mode 0x100 camera transition called from
`func_151283B8`. See [Note 3615](3615-game-actor-view-camera-match-20261221.md)
for the original reconstruction.

Reordering local declarations recovered 13 loads and stores for sensitivity,
projection, scale and the X and Z offsets. The [verifier](../../scripts/verify-actor-view.py)
reverses just those stack operands and checks the previous IDO digest and
113 relocation sites. The 176-byte frame and all 1,228 raw words apart from
those operands are unchanged. The remaining 194 guards include two insertions
for the 1,230-word slot. The camera state pointer still spills at SP+0x50
instead of SP+0x54 in 44 directly corresponding loads and stores.

The private N2164 replay used the current non-volatile reset helper prototype.
All 2,048 paired MIPS cases agreed across 37 call sites. At -O0 and -O2 the
native SDK32 fixtures each matched 6,787,236 bytes of state and call data.
Helpers used controlled responses. No live gameplay test was run.

Focused production Make preserved all 1,475 object hashes, the ELF, map,
binary and progress. The US ROM matched all 67,108,864 bytes with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
