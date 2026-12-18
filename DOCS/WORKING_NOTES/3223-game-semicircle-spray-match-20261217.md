# 3223 - Semicircle particle spray

Retail `func_150BFA7C` calls `func_1518CD20` at 0x150BFE34 and 0x150BFEF4 with priority 255 and zero context. The caller remains unmatched. The replay used its retail argument setup and call sequences.

The routine requests two arrays with room for one extra point. If either allocation fails it returns before generating points. The final point is the center of a semicircle with radius 114. Transforming the points and center together gives a common origin for the emitted velocities. Successful effects receive a four-byte payload at offset 0xA8.

## Match evidence

- IDO emits 295 instructions in a 288-byte frame. Three adjusted exits and six loop scheduling guards reproduce the two independent halfword updates and the retail branch-likely delay slot. That slot duplicates the loop header load on taken branches. Eight relocation guards bind four constants to `D_800A7450`. The padded function matches all 296 retail words at its original address.
- The definition follows the other functions so the compiler appends 16 constant bytes after the existing tables. All 60 neighbors retained their compact and padded instructions and relocations. All 308 table entries retained their function and relative target. Five link layouts matched the independently assembled retail code.
- Both retail call sites and all seven providers were checked. With helpers simulated, 96 cases agreed across retail, raw IDO, padded and linked code. They exercised every count from 25 to 35 and failures of either or both allocations. Only the two divide-by-zero traps at words 206 and 256 were skipped.
- Native 32-bit replay passed at -O0, -O2 and -O3 and caught six mutations. Hardware and gameplay remain untested. The sibling port's generated references were left unchanged.
- Private and ordinary Make produced the predicted ELF `5b56a0c04efbd320456fe772874b3a38e868e4555581762e9d8a8028725badb4`. The comparison preserved 5,947 other named functions and 189,088 protected bytes. The private archive `target-qualified.zip` has SHA-256 `a5545318f7d61796f082dfdbf02d27bc42ed4e245472cc7192569a647baf2f90`.

The recount gives 5,187 / 5,527 overall (93.85%) and 4,514 / 4,854 Game (93.00%). Another 64 matches reach 5,251.
