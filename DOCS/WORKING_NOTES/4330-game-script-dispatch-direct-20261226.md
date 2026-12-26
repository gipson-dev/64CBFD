# Script node dispatcher directly from C

[Note 2758](2758-game-script-node-dispatcher-guarded-byte-match-20261129.md) records the original recovery of func_1509BA04. Its native alias is dispatchScriptNodes. Putting the shifted key first in each bitmap address expression restores both retail ADDU operand orders at offsets 0x98 and 0x138. The count and head are still captured before reset. Each node's next link is read before callbacks and the second bitmap read still uses the updated pointer and contents.

All 103 words and 18 relocation sites match directly with the original 80-byte frame. The 16 other functions retained their raw words and relocations. Independent padding and assembly reproduced the whole fitted object. The existing pointer diagnostics in game_C8950.c at lines 67 and 70 and duplicate recipe warnings remain.

Run python3 -B scripts/verify-game-script-dispatch.py under WSL after linking. This uses the existing execution fixtures with the installed source and checks the reset and unlink helpers against the historical digests. It compares retail, unguarded IDO output and fitted code without swapping operands.

The guest comparison covered 987 isolated cases and 3,841 connected cases. All 102 reachable words executed. The three known call sites passed 384 cases across their JAL and delay slots. Fault checks covered 937 access cuts and 326 sparse faults. Native SDK32 runs passed 8,736 cases per profile at -O0, -O2 and -O3 with LTO, strict aliasing, trapping UBSan, seven behavioral controls and two ABI controls. Handler and free calls are modeled. No complete parent execution, hardware or gameplay run is claimed.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 linked C functions match without drift. The assembly audit passed for 132 slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,428 guard rows remain across 1,205 functions, including 1,144 Game, 59 Init and two Debugger routines.
