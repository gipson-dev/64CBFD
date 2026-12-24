# Shared actor controller - 2026-12-24

Converted func_150CE740 in conker/src/game/generated_FB600.c. The two dispatch blocks in func_1504A730 at 0x1504AB00 and 0x1504AC50 select the same pointer through interaction 31 and secondary slot 33. Both pass the actor in a0. The single-player branch clears the controller index before reading speed and heading. A signed halfword gait temporary recovers the original v1 allocation.

IDO emits 497 matching words with 72 relocations and a 72-byte frame. The three trailing zeros belong to the retail symbol. Tools c248b186 retains that extent and accepts the exact five-function C owner alongside the old assembly variant. Changes to the controller, the bounds routine and the 291.0f pool were each rejected. No guard rows added.

Run python3 -B scripts/verify-150ce740-controller.py from the repo root with Unicorn and the US build available. Each of retail, raw IDO and linked code passed 512 cases covering both routes, standard and special actors, input masks and movement thresholds. All eight external helpers were simulated. The checks rejected changes to both gait values and the action timer. A separate private 32-bit native harness passed at -O0, -O2 and -O3 with undefined-behavior traps and rejected three controls. Gameplay was not tested.

An incremental Make run forced the owner and suppressed shared padder timestamp rebuilds. All 1,475 objects, map, ELF, binary and 189,088 protected bytes remained unchanged. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,902 converted functions match after linking. There are 95,863 guard rows and 4,110 guard-free functions. The inventory has 149 assembly slots (104,288 bytes) and 12 Game frames left for review. No host-port source change.
