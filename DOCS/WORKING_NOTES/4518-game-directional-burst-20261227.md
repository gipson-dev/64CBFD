# Game directional burst

[emitDirectionalBurst](../../conker/src/game/generated_19A8B0.c#L1180) (`func_15170500`) now emits all 184 words and eight relocation sites directly. This retires the 185 guard rows from [Note 1420](1420-directional-burst-guarded-byte-match-20261015.md), including the omitted duplicate zero transfer.

The horizontal velocity locals hold the yaw components before multiplication by the polar cosine. Setting vertical velocity to zero between the sine and polar cosine calls and naming the scaled X and Z products restores the original 256-byte frame and instruction schedule. The extended mode still snapshots the default angle before drawing the random value.

The current caller in generated_1A89B0.c passes a signed word for Y. The native regression now passes the full sum of a signed halfword and 68, including results above 32767. The factory interfaces narrow this value to a signed halfword. This supersedes the older halfword Y description in Note 1420.

## Verification

- Run `python3 -B scripts/verify-directional-burst.py` after building. It checks the fresh IDO body and relocation bindings against production and the bound bytes against the ELF and US reference at ROM offset 0x19D9B0.
- Private and installed runs each covered all 184 instructions in 4,608 guest cases, including both 31-word and 49-word factory packets. The suite compared 944 fault prefixes, two yaw stack mutations and 18 ABI cases across the three retail caller windows.
- Another 576 pairs used the actual random generator, trigonometric table, both factories and allocator wrapper, including allocation failure. Lower heap and registration behavior remains modeled.
- Native 32-bit tests passed 262,144 cases each at -O0 and -O2 with UBSan. All seven native negative controls failed as intended. No hardware or gameplay test was run.
- Focused Make preserved the complete 30-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,797 guard rows remain across 1,001 Game, 57 Init and one Debugger function.
