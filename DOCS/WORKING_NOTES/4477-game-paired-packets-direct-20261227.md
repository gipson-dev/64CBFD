# Fixed-size owner packet callbacks match directly

[attachSize20EffectPacket](../../conker/src/game/generated_179F30.c#L882) (func_1514E00C) and [attachSize16EffectPacket](../../conker/src/game/generated_179F30.c#L937) (func_1514E194) now each emit all 98 words and seven relocations directly. This removes all 22 guards described in [Note 2300](2300-game-paired-packet-callback-match-20261112.md).

Each assignment has its own source line under IDO -O2 -g3. The four private tail bytes are cleared in ascending order before the packet escapes. This preserves the retail store order, including the descriptor color bytes and runtime vectors. Both paths retain the 256-byte frame, capture the owner byte before allocation and forward even a null result to the attachment helper with key 6.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_paired_packets_live` with tools cb4d0ad3. The test independently compiles the owner, compares both raw bodies and bindings with the production object, checks zero guard rows and compares the linked slots with retail offsets 0x17B4BC and 0x17B644.

Each callback passed 80 guest cases covering all 98 words and 80 cases through the dispatcher window in func_1514D15C. The 32-bit native harness passed 1,024 cases per callback at each of -O0, -O2 and -O3 and caught nine negative controls. Helpers are modeled. These checks cover the dispatch window only. Gameplay was not tested.

The 78-function object matched. All 1,475 production object hashes, ELF, map, binary and progress CSV were unchanged. Existing pointer conversion and Make recipe warnings remain. The complete 67,108,864-byte US ROM passed byte comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,153 guard rows cover 1,021 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The assembly audit retains 132 slots.

## Follow-up

The same source layout reduced the private func_1514D64C trial from 44 to 14 differing words. The compiler frame is still 0x130 instead of 0x128 and the second packet uses different floating-point registers. The production function and its guards are unchanged.
