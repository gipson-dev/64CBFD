# Game menu radial packets

[emitScaledMenuRadialPacket](../../conker/src/game/generated_E4070.c#L904) (func_150B85C0) scales radius and height and returns the factory result. [emitMenuRadialPacket](../../conker/src/game/generated_E4070.c#L960) (func_150B879C) computes its own direction, preserves the sampled bonus on success and returns 1 even if allocation fails.

Writing the high flags as 0x4000 | 0x8000 preserves the 0xC000 mask and leaves both random draws in order. IDO now combines the low flags before loading the final float. This recovers the original instruction order and temporary registers in both routines and removes 19 guards from each.

| Function | IDO words | Frame | Relocations | Slot padding |
| --- | ---: | ---: | ---: | ---: |
| func_150B85C0 | 119 | 152 | 7 | 0 |
| func_150B879C | 142 | 168 | 21 | 3 words |

## Verification

The [radial packet regression](../../scripts/verify-menu-radial-packet.py) compares the raw and fitted code and relocation targets, checks the linked ELF against the US image and exercises the callers.

- The scaled routine passed 384 MIPS cases per stream, checking all 112 descriptor bytes and the return value. The 484-word parent passed 129 cases including 128 calls at 0x150B7D94. SDK32 checks cover the 98 initialized bytes and reject eight controls.
- The callback passed 3,072 MIPS cases, 195 dispatcher cases and 80 factory cases. Its SDK32 test passed 8,192 cases per optimization level and rejected 17 controls.
- Both native suites used UBSan at -O0, -O2 and -O3. The neighboring particle emitter also passed its regression. Tests model external providers. No gameplay or hardware run was performed.
- All 1,475 production object hashes, ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match without drift. The audit retained 132 assembly entries. The complete 67,108,864-byte US image matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

85,839 guard rows remain across 967 Game, 56 Init and one Debugger function. Compiler-only matches total 4,279 Game, 436 Init and 180 Debugger.
