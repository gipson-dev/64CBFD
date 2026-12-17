# 3190. Segment particle emitter

2026-12-17 · N556 · `func_151BD43C` · `conker/src/game/generated_1E73B0.c`

## What the callback does

The retail dispatcher `func_15134E48` loads the signed selector at effect offset 0x47. Selector 4 chooses `D_80089B38[4]` at VA 0x80089B48, ROM 0x22E608. The call at 0x15135178 passes the segment endpoints and two step-vector pointers in registers, then a fraction and effect pointer on the stack. This callback ignores the step vectors. The linked table is exact. The dispatcher still has a placeholder body in production, so the connected test uses its original assembly window.

The emitter skips owners whose byte at 0x74 has low nibble 15. Otherwise it draws six random values and builds a particle descriptor. Velocity is the endpoint difference multiplied by the effect's speed. The offset starts relative to the owner and advances by velocity times the supplied fraction. A successful allocation receives a four-byte payload at 0xA8 and an eight-byte owner record at 0xB0. Failed allocation skips both copies.

## Direct match

The 184-byte frame, all 197 instructions and all 15 relocation records match the original assembly. Expressing the six mode bits separately and using signed bytes for both negative sentinels let IDO reproduce the register assignments. The guard ledger is unchanged. Ten GNU links at five placements matched, including the original address. All 56 neighboring functions and the constant pool stayed fixed.

## Verification and limits

- The guest model ran 512 fixtures each against the original and compiled streams through the retail caller window. It covered all 197 instructions and checked the order and arguments of modeled random, allocation and copy services. It detected 33 instruction mutations. For word 57, bit zero was already set upstream, so the effective negative control cleared bit nine.
- The 32-bit native harness passed 512 fixtures at each of `-O0`, `-O2` and `-O3`. These included 32 skipped emissions, 240 successful allocations and 240 failures per run. Five C mutations were detected. The record copy preserves three unspecified tail bytes. The guest model seeds those stack bytes, while the native check compares only the defined pointer and identity fields.
- Both isolated and installed suites passed 447 tests. The shared tools audit verified 11,471 unchanged files. Independent assembly substitution, whole-image prediction and ordinary production Make agreed. The 622 changed bytes comprise 620 code bytes and 2 symbol-size bytes. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed.
- The sampled PC-port output still has an empty emitter. Active host build provenance is unverified. No port code, frozen Release artifacts or saves were changed. These checks establish a decompilation match without a hardware or gameplay test.

Production ELF SHA-256 `eb19dc99f3e940ba6b5ade9325404ee94cc994b5e9e038911919d5d4df03eb35`

Private archive SHA-256 `17b8a418d7e8510ed716f56a2d3d3c33f9f8860058457f82f326f2e86fc0cc9f`

## Progress

Total **5,154 / 5,527 (93.25%)**, Game **4,481 / 4,854 (92.32%)**, zero drift. Another 97 matches reach 95%. This file has 53 of 57 matching slots.

Next investigate `func_151BA084` at ROM table entry `0x22E6F4`. Its 249-word slot has 227 differences. All nine direct call sites target matching functions.
