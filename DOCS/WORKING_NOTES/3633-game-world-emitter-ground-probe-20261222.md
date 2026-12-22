# World emitter and ground probe - 2026-12-22

[func_151C0098](../../conker/src/game/generated_1ED0F0.c) now emits all 147 words at ROM 0x1ED548 directly from C with no word guards.

## Caller and layout checks

The Game image contains three direct calls. At 0x1509D43C and 0x15194F98 the caller supplies an actor position raised by 50 units, emission enabled, slot 255 and context 1. At 0x151C1370 the flag comes from the inverted low bit of the byte at offset 0xC8. Slot and context come from offsets 0x0C and 1 of the second record.

The descriptor uses the same eight-byte prefix as func_150D7120 and the point emitter body from Note 3631. The 36-byte height result matches generated_71820.c. The four initial effects run unconditionally. Emission adds the world packet and, with an actor, starts a probe 100 units above the point with a lower threshold 1,000 units below it. A hit submits the returned triangle and height with the updated probe X and Z, then calls func_151C0644 on the original point.

## Verification

4,608 MIPS cases covered all slot bytes, emission values 0, 1 and 255, null and present actors, and query returns 0, 1 and -1. Hooks changed the input point and probe between calls to test read order. Native 32-bit tests ran 9,216 calls at -O0 and -O2 and rejected ten mutations. These tests check arguments and packet contents. Visual behavior remains untested.

The production build preserved the full object, ELF, map, guard ledger and 189,088 protected bytes. Only func_151C0098 changed language in the combined and Game reports. Both Make targets were current on the next dry run.

- Final object SHA-256 `8ab42498c2f33559ac26a1881bb0c954d492ecec821327c9c52e7063f1ed806d`
- Final ELF SHA-256 `35e1e594002c62fc85efbec06c60e779cf85f41a0d42d72d5c655b28586ed4ab`
- The [US verifier](../../scripts/verify-us-rom.py) confirmed the extracted image and every byte of the 67,108,864-byte cartridge, SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,526 converted functions match with no address drift. Four assembly entries remain in this file. Inspect func_151C1D5C and its caller func_151C196C together before tackling func_151C0698 and func_151C1180.
