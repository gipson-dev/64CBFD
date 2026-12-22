# Sound position callback - 2026-12-22

Recovered func_15114CC4 in generated_13D350.c. The wrapper func_15114F04 passes the callback address to func_1001001C as a lookup key. Init func_10011624 supplies seven arguments through the record callback and removes the record on nonzero return. The third argument points to volume. A null source or a silent repeat returns one. Otherwise the callback sets the word at +0x1C and copies three signed halfwords from source +0x10 to record +2 before returning zero.

## Checks

- IDO emitted 24 of 24 words directly, with no relocations or guards in the function. Returning zero inside the copy branch kept the success path in the retail return register. The owner uses its existing jtbl_800A2E00_game binding.
- Private and production checks exercised 32 MIPS and 32 native cases each, including null source, full-width volume and initialization flags, signed coordinate limits and unchanged surrounding bytes. Inverting the initialization test and copying X into Z both failed. Scene motion, fade and sound selection regressions passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only this row changed language in the overall and Game CSVs.
- All 5,551 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.

## Remaining work

The private func_1511DF6C trial has the retail 517 words and 120-byte frame. Its best trial still differs at 118 words. Revisit the distance calculation and floating-point register lifetimes before adoption. No credit or guards added for that trial.
