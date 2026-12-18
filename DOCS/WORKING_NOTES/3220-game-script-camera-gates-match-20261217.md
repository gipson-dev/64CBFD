# 3220 - Script camera gates

`func_15130230` dispatches slot 6 of `D_80089670` through 0x80089688. When query 0x5071 returns zero, the target and active flag determine whether the callback requests or releases slot 3. A target of -1 takes the release path.

When 0x5071 is set and 0x5072 is clear, query 0x93 gates the distance update. The active path clamps (distance - 300) / 900 to [0, 1]. The callback copies three coordinates only when flag 4 at offset 0x5F0 is set, lookup 16 returns a source and the destination byte at 0x65 is set.

## Match evidence

- IDO emits 337 instructions in a 56-byte frame. Six expected-word guards exchange v0 and v1 for the target and -1 comparisons. All 43 relocations and three zero alignment words agree with retail. Five link layouts passed.
- The dispatcher and eight provider slots match retail. With helper calls simulated, 2,048 cases agreed across retail, unpatched IDO, padded and linked code. The replay executed 335 instructions. Words 191 and 199 duplicate moves skipped by unconditional branches.
- Native 32-bit replay passed at -O0, -O2 and -O3 and detected all six mutations. Hardware and gameplay remain untested. The sibling PC port contains generated references only in this workspace and was left unchanged.
- Private and ordinary Make produced the predicted ELF `3580b38aeaf61beaed8c7cf49bd55afcc1eced21dd3fcee49df80f3636a054a1`. The comparison preserved 5,947 other named functions and 189,088 protected bytes. The private archive `target-qualified.zip` has SHA-256 `77e48e5b24e4d40cea676e728ce6574273adefec9fcfc6fbf5ba5536d8b69007`.

The recount gives 5,184 / 5,527 overall (93.79%) and 4,511 / 4,854 Game (92.93%). Another 67 matches reach 5,251.
