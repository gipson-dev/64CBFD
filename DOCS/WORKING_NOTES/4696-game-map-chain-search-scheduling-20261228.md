# Game map chain search - 2026-12-28

[findMapNodeByKey](../../conker/src/game_131F30.c#L551) (func_15105C24) emits all 46 instructions and four relocations directly under IDO -O2 -g3. The last word of the 188-byte slot is zero alignment. This retires all 40 guards from [Note 2585](2585-game-map-chain-search-guarded-byte-match-20261120.md), including the omitted address addition.

A row holds 104 pointer slots on the 32-bit target. Indexing by row and selected column recovered the 0x1A0 stride and folded the column table address into the load. Two byte counters and the explicit next-node branch reproduce the loop delay slots. The GCC path copies each pointer out of the shared byte array to avoid aliasing through an incompatible type.

The search visits both rows of column 35 before the two rows of column 95. It returns the first node with type 0x2E and the full requested key. The [caller](../../conker/src/game/generated_18A8F0.c#L893) uses that node's attachment at +0x98. A detached first match yields index -1 even when a later match has an attachment.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-map-chain-search.py` with Unicorn, the production build and US image. Fresh IDO output matches the fitted object. The test binds all four relocations, compares the slot, selector table and caller with the ROM and checks the sole aligned direct call at ROM 0x18D084.
- The original caller and search passed 3,888 MIPS cases. Each of four lists independently covers empty, wrong type, wrong key, head match, tail match and detached match for three keys including both signed extremes. The verifier compares the returned pointer and all four arguments to the modeled command submission. It does not run downstream command handling or gameplay.
- SDK32 at -O0, -O2 and -O3 passed 1,875 cases per profile and caught both wrong-type and reversed-column controls.
- The other ten raw functions retained their bytes and relocations against 4242a7a5a. All 772 native aliases are distinct. Unrelated IDO warnings at lines 314 and 316, native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
