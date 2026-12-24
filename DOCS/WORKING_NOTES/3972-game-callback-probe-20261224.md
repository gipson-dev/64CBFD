# Conditional callback probe - 2026-12-24

This supersedes Note 034 for func_1515FB70 in conker/src/game/generated_18A8F0.c. The dispatcher func_1515F270 passes two pointers through D_8008B090[2] at 0x8008B098 and ignores v0. A scan of the US image found one absolute pointer and no direct J or JAL encodings. No runtime reachability claim is implied.

Retail reads actor byte 0x3B and only reads the signed settings word at 0x1C when that byte is one. It never writes either record. The volatile read preserves the access on other compilers. The redundant short circuit retains IDO's sign test even though both paths return. The second comparison has no observable effect and its original spelling is unknown. All nine raw words match without relocations or guards.

Removing the final pragma exposed a missing compiler profile in the standard generated-slice rule. The first build stopped on a stale patch for func_1515D914. The standard rule now honors RETAIL_UNROLLED_FUNCTIONS for that neighbor and func_1515E544, as the mixed assembly rule already did. The padder and guard file are unchanged.

Run python3 -B scripts/verify-1515fb70-probe.py with Unicorn and the US build available. Direct and slot-2 calls cover all 256 flag bytes and five signed inputs, including both limits. All 2,560 cases per image passed for retail, raw IDO and linked code. Moving either read or changing the flag constant was detected. A private 32-bit native harness passed 768 cases at each of -O0, -O2 and -O3 with undefined-behavior traps and rejected writes to either record.

Incremental Make compiled the owner twice, suppressing timestamp rebuilds for shared dependencies. All 1,475 objects, ELF, map, binary and 189,088 protected bytes remained unchanged. Independent verification reproduced the complete 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,903 converted functions match after linking. There are 95,863 guard rows and 4,111 guard-free functions. The inventory has 148 assembly slots (104,252 bytes) and 12 Game frames left for review. No host-port source change.
