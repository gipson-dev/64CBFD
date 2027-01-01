# Game orbit offset scheduling

[updateOrbitCamera](../../conker/src/game/generated_14F8F0.c#L21)
continues [Note 4911](4911-game-orbit-camera-range-20261229.md).
An IDO-only label separates the pitch offset from the heading rotation.
The multiply and two offset stores now precede the independent stack
reload at word 145. That reload matches directly, bringing the total to
286 of 336 words. The other three instructions still require guards.
The 120-byte frame, 28 relocation bindings and neighboring function
remain unchanged.

The orbit test at tools revision ec23afe8 checks the sequence and all
50 guard pairs. A private replay compared writes and modeled helper
arguments across 4,096 retail, raw and fitted cases per stream, reaching
331, 330 and 331 words respectively. Native fixture runs passed at
-O0, -O2 and -O3 with 4,096 cases each. All six mutations were caught.
Gameplay was not tested.

Production evidence in conker/build/asm-5306-private matches 1,475
objects, ELF, binary, map and progress against 013750d0c.
The 67,108,864-byte US ROM retains SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
