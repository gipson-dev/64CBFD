# Randomized short packet emitter matches directly

[emitRandomizedShortPackets](../../conker/src/game/generated_17CAF0.c#L1861) (func_15153298) compiles to all 231 retail words with 14 relocations. The 103 guards are gone. The [single caller](../../conker/src/game/generated_108E90.c#L142) at 0x150DBC30 supplies a 64-byte input, channel and owner argument 1. The packet also copies a separate owner from the input.

The scaled coordinates now truncate to signed 32-bit integers before masking the low eight bits. This recovers the original register allocation and avoids narrowing large floating-point products directly to signed bytes. The three color copies precede the zero bytes, and fixed34 precedes zero0C. Those two store-order changes remove the remaining scheduling differences. The 56-byte packet starts at sp+136 in the 192-byte frame.

## Verification

Run both from the repository root with a US build present.

```sh
python3 -B scripts/verify-short-packet-factory.py
python3 -B scripts/verify-wide-packet-factory.py
```

Both use [shared checks](../../scripts/verify_effect_packets.py) for raw IDO output, fitted relocations, linked bytes, direct calls and native controls. The short packet oracle covers all 256 modes and all 223 non-trap words. Byte comparison includes the eight division traps. Native tests exercise negative fractional coordinates, the signed byte boundary, input mutation, and distinct owners. Changing the scale or dropping the live speed base fails the harness as expected.

The [wide packet](4462-game-wide-packet-factory-20261227.md) regression covered both callers and 175 non-trap instructions. Each routine passed 256 guest cases and 256 native cases per profile at -O0, -O2 and -O3 with UBSan and two negative controls. These tests model helper calls and do not establish gameplay behavior.

The private 41-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,554 guard rows cover 1,039 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
