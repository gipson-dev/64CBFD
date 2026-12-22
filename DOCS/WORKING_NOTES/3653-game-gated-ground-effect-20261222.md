# Gated ground effect - 2026-12-22

## Handler 3

func_15158D2C dispatches func_151A9CA0 through D_8008AFD0 slot 3. The handler returns immediately when the attached state exists and byte +0x95 is nonzero. Otherwise it probes 300 units down from the actor's alternate height plus 100 when that height exceeds -9500. At or below the threshold it starts from the actor's Y coordinate plus 150.

On a hit it submits effect 1 at the returned height and requests sound 8. Both hit and miss paths call func_151AA264 and func_151ABE00. The early return skips both.

## Related trials

The best of 32 isolated variants of func_151A9AA4 kept the 63-word length but differed at six opening schedule words. The func_151EF610 trial still reused the global address instead of emitting separate load and store address pairs. Both remain in assembly without credit.

## Checks

- Removing the redundant owner alias and declaring the actor pointer before the position array recovered the 64-byte frame and the probe pointer spill at +0x2C. IDO emitted all 72 words directly. Seven relocations resolved to retail with no guards.
- 48 MIPS cases entered the linked dispatch block with controlled callees. The tests covered null and non-null state, both sides of the threshold and equality, hit and miss results, arguments, call order and saved registers.
- Native 32-bit tests ran 5,140 calls across -O0 and -O2 including all 256 gate-byte values. All ten mutation controls failed as expected. Constructor and linked effect refresh regressions passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only the handler row changed language in the overall and Game CSVs.
- All 5,564 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
