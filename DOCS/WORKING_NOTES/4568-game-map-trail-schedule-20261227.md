# Game timed map trails

[emitTimedMapTrails](../../conker/src/game_131F30.c#L108) (func_15104C44) now initializes the first control point height before the color bytes and writes the second control point in XYZ order. Those two source changes reduce the guard count from 52 to eight. IDO emits 229 of 237 words directly. All 27 relocation sites and the 224-byte frame are unchanged.

The remaining guards exchange four instruction pairs at word indices 64/66, 65/67, 69/70 and 73/74. This includes two newly guarded locations at 69 and 73. No operand or binding changes are needed. A seven-word alternative reversed the reads at emitter offsets 0x10 and 0x1C and failed the ordered memory comparison.

## Verification

- The [regression](../../scripts/verify-map-trail-schedule.py) checks each expected and replacement word, the full permutation, ELF and ROM bytes and six GNU link layouts. The control-flow comparison covers the complete loop, ordered floating-point operations and helper boundaries. It rejected 31 mutations. Eight guest controls were also detected.
- Both guest streams visited all 237 instructions over 608 cases. All 80 copied packet bytes matched. An additional 61 dispatcher scenarios exercised slot 60 and 25 of the 45 caller instructions. This covers the callback path only.
- The current shared MapTrailPacket and emitter source passed 608 SDK32 cases per profile at -O0, -O2 and -O3, including 304 through the parent per profile. Nine source controls failed as expected per profile. The tests do not claim hardware FCSR behavior, portable NaN payloads or visual gameplay acceptance.
- All 1,475 production objects and the ELF, map, binary and progress CSV stayed identical. The assembly audit retained 132 entries. All 5,919 linked C functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Duplicate Make recipe warnings and two unrelated pointer warnings remain.

85,054 guard rows remain across 951 Game, 56 Init and one Debugger function. The compiler-only count remains 4,911 of 5,919 (82.97%).
