# Framebuffer and trail guards - 2027-01-02

Two reductions from [Note 5471](5471-game-radar-guard-removals-20270102.md)
passed the exact removal check. Neither function is guard-free.

[runFramebufferEffectLists](../../conker/src/game/generated_18D250.c#L39)
uses a byte for the callback gate. Its only assignments are zero and one.
The address never escapes. IDO now emits the immediate one at 0xE4.
The raw function has 109 words, with 58 guards for the 117-word slot.
The guest model passed 4,776 cases and covered all 117 retail words.
There is one redundant raw depth read. The native harness passed 4,748
cases at each of O0, O2 and O3.

[updateActorTrailPoints](../../conker/src/game/generated_1E37D0.c#L181)
compares the newly advanced head with the tail. Both are plain signed byte
fields. Exchanging operands recovers the branch at 0x278 without changing
the condition. The 210 raw words need 65 guards for the 213-word slot.
Retail, raw and fitted MIPS passed 456 scenarios each, including 694 wrap
iterations. Native O0, O2, O3 and LTO passed 2,048 executions per profile.

The tests used the existing guest and native models with current sources,
private raw objects and retail slots in conker/build/asm-5588-private.
Callbacks and helper effects were modeled. No live gameplay was tested.

The map dispatch follow-up should use the signed table declaration from
game_30E90.c at allocation and a signed mask local. This recovered 0x78
in a private full-owner compile without changing any neighboring function.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
