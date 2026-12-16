# 3145. Paired attachment update

On 2026-12-16, `func_150FA1B8` replaced a zero-return placeholder in `conker/src/game/generated_126F60.c`. The production recount gives **5,109 / 5,527 (92.44%)** overall and **4,436 / 4,854 (91.39%)** in Game. All 418 remaining differences are in Game. Address drift is zero. **142 more** matches reach 95%.

## Record and children

The two callback table bases in `func_15149264` reach the same word at `0x8008A61C` via slots 77 and 87. The original constructor `func_150F9BB0` selects 77 and copies a 24-byte payload to offset `0x28`. The first word points to the owner. The next byte holds its identity. Two pairs of child pointers begin at payload offsets 8 and 16. The constructor remains a stub in the current C source.

The callback expires the record if the owner is inactive or its identity has changed. With a matrix, it calls `func_15145EA4` on four vectors and writes each start and end pair to the children that exist. Without a matrix, it clears their enable bits. The last loop runs on either path. A signed lifetime below ten sets both primary dimensions and the secondary scale to zero.

## Match and verification

- IDO emits the original 172-word length and 168-byte frame. 153 words match directly. Six guarded changes move two independent output addresses ahead of four input address loads, carrying their high relocations with them. Thirteen more rotate the loop counter, child and array registers in the final loop. No instructions were added or removed. The Makefile binds the single scale literal to `D_800A1D94`.
- The guard check reproduced the padded body from those two transformations alone. All 19 guards rejected both a stale word and incorrect relocation metadata. All 11 relocations were checked across five placements and ten links. The 17 other functions retained their instructions and bindings.
- The raw and padded routines each passed 256 direct cases and 32 through the original dispatcher. The transform service was simulated to check its inputs, the four outputs and changes to the record during the call. Tests covered all 16 presence masks, stale identity, owner inactivity, matrix absence and lifetimes around ten. The 32-bit native fixture passed 128 cases at each of `-O0` and `-O2`. The tests detected ten instruction mutations and eight image changes.
- Private and production builds agreed with the independent original-assembly link and full image prediction. Of 673 changed bytes, 532 belong to the callback and 141 to ELF metadata. All 1,454 other objects and 189,088 protected data bytes stayed fixed. The installed and isolated suites each passed 317 tests. Both tools checks passed and 11,411 prior files were rechecked.
- The sampled PC-port scene still contains a stub. No gameplay result is implied. Release builds and saves were untouched.

The production ELF SHA-256 is `30415c555b6df016ecc32637085a4c78c4a54a5f7a22a3e299ff195970731972`. The private evidence archive SHA-256 is `4a69c022cf92e7486fd4e34dd873e1c1f65a34424ae06763257f7edb57a401c8`.

## Next

Recover `func_150F9BB0` and verify the constructor's allocation failures, child setup and record payload against this callback. The other two unmatched slots in this file are `func_150FA520` and `func_150FAE18`.
