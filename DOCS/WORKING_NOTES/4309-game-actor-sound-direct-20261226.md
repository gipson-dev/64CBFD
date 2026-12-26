# Actor sound effect lifetime directly from C

[Note 2827](2827-game-actor-effect-sound-packet-match-20261202.md) originally qualified `func_15138120` (`submitActorSoundEffect`). Expressing the special descriptor lifetime as one conditional assignment recovers the retail ordering of the constant loads at offsets 0xB8 and 0xBC. The actor mask 0xE still selects 120 or 240 frames. Other descriptors retain 600 frames. No changes to the category gate, packet fields, sound call, or attachment argument.

Run `python3 -B scripts/verify-game-actor-sound.py`. IDO emits all 112 words with 10 relocation sites and a 136-byte frame. The other 57 raw functions retained their bytes and relative relocations. Raw, fitted, linked and retail bytes agree after binding. The live replay covered 1,940 guest cases across all 112 words, 249 fault-prefix executions and 162 caller-window executions across func_15138BC0, func_15138C80 and func_15194B1C. Native tests passed 1,301 cases per profile at -O0, -O2 and -O3 and rejected seven negative controls. Providers are modeled. No live gameplay was tested.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and pointer/integer warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,667 guard rows remain across 1,222 functions, including 1,161 Game, 59 Init and two Debugger routines.
