# Contact effect emission - 2026-12-24

Converted func_150DA67C in conker/src/game/generated_105FC0.c. The JAL at 0x150D96F0 in func_150D942C passes the motion record, the contact at SP+0xE8 and velocity at SP+0x150. A zero state bypasses the call. The callee also checks for zero. For state two or greater, surface types 0x33 and 0x3A select the special particle packet. Other contacts use directional or triangle trails. State one also emits ground effects. Three independent accumulators use strict greater-than-one thresholds.

The 456-byte frame and all 66 relocations are present in the 507-word IDO body. The 509-word symbol includes an extra zero after the floating-point register transfer and final alignment. The 26 new checked rows cover those two zeros, four branch displacements and two scheduling groups of seven and thirteen words. Future guard reduction should target the zero at word 61, the rate load from D_800A0BB8 and the temporary vector address at SP+0x6C. The other compilers explicitly sequence the random draws whose order IDO chose for the flag and ground-effect expressions.

Run python3 -B scripts/verify-150da67c-contact.py from the repository root with Unicorn and US build inputs. The guest check executes the real caller for nonzero states and probes zero directly. For each of retail, raw IDO and linked code, 384 cases compare packet contents, rates, copied payloads and traces of eight simulated helpers, including allocation failure. Three instruction mutations were detected. A separate private 32-bit native test passed at -O0, -O2 and -O3 with undefined-behavior traps and rejected three mutations. No live gameplay claim.

Incremental Make rebuilt one owner with shared dependency timestamps suppressed. All 1,475 objects, map, ELF, binary and 189,088 protected bytes remained unchanged. Independent verification reproduced the entire 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,904 converted functions match after linking. There are 95,889 guard rows and 4,111 guard-free functions. The inventory has 147 assembly slots (102,216 bytes) and 11 Game frames left for review. No host-port source change.
