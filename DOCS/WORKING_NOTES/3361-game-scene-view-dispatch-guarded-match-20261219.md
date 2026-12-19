# Note 3361 - Scene view dispatch

The call at 0x15019534 in `func_15019464` passes a display list and scene number. The dispatcher clears 24 bytes in two banks, sets up geometry, handles optional screen fills and wraps the view angles. The caller now uses a typed display-list pointer. The fifth float passed to `func_151108C4` is yaw. The callee ignores it. The caller object, the limit helper and the other 32 neighboring functions retain their compiled code.

The conditional call at 0x1511027C indexes D_800891D8 by the byte at offset 8 of the current scene record. Slots 0 through 4 point to `func_151103C8`, `func_150F9AB0`, `func_150D1810`, `func_15110600` and `func_15111AF4`. Slot 4 remains unmatched. The dispatch signature describes the arguments supplied at the MIPS call site. Some providers ignore trailing arguments.

IDO emits 267 words with a 72-byte frame. 251 words match directly. Sixteen guards restore integer registers and the ordering of two independent stride updates. Four guarded positions retain their relocations. The padder rejected stale code and relocation metadata at +0x168. Seven link placements passed.

Retail, raw C and guarded MIPS agreed on 2,048 cases entered through the caller JAL and delay slot. The tests used controlled helpers and all five callback slots. Native GCC at O0 and O2 reproduced 221,184 bytes per run covering the list, cursor, cleared bytes and call trace. Mutations to culling, clear value, callback condition and sync command were detected. This does not establish live rendering or the behavior of callback bodies.

Both Make builds matched ELF SHA-256 `cc03f99424cb864d13d8fda6ddaa3d2d9806071f233262bfbead25303c7213da`. The prediction includes the target slot and symbol size plus nine symbol and string table permutations involving 22 entries. All 5,947 other functions and 189,088 protected bytes stayed fixed.

Total 5,322 / 5,526 (96.31%). Game 4,649 / 4,853 (95.80%).
