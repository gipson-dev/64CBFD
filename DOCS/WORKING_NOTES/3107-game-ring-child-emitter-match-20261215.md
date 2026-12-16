# 3107. Ring child emitter, 2026-12-15

`func_15198D88` now compiles directly to all **201 words** in the US slot at `0x15198D88..0x151990AC` (end exclusive). The previous empty body and slot padding differed in 192 positions. The existing IDO profile emits the 296-byte frame and all 14 relocations with no target guards. The conversion totals and patch ledger are unchanged.

## Interface and behavior

The [ring update](2657-game-actor-ring-emitter-guarded-byte-match-20261123.md) calls this helper at `0x15196DA4` when the first child counter exceeds one. It passes the owner and transformed endpoint. The call site and all 383 caller words still match.

The emitter captures the payload at owner offset `0x98`, selects a 36-byte preset with the byte at payload offset `0x74`, and copies the owner position into the request once. Each iteration draws the speed factor and two byte angles, makes four angle lookups and offsets the live endpoint. It draws count and lifetime using unsigned remainders with inclusive ranges, then samples gravity and threshold. Velocity is the difference from the live owner position scaled by the speed factor. The routine submits the same request, motion and render objects to `func_15147DA0`, subtracts one from the captured payload's counter at `0x7C` and repeats while it exceeds one.

## Checks

- Reused the existing effect point, payload and request types. Explicit byte masks on the random angles and the order of the local variables reproduce the retail register and stack layout. Both object padders agreed. Fifteen GNU links tested five placements, including low halves on both sides of the signed carry boundary.
- Updated the [compact object manifest](../../tools/experiments/game_particle_ring_state_15199a10_owner.json) after checking every function. The 68 other bodies and their relative relocations stayed fixed. The shared float literal still belongs to `func_151987CC`. The binder rejected all 413 invalid inputs covering the old and new profiles, literal bits, target words, neighboring functions and relocation positions.
- [Emitter tests](../../tools/tests/test_game_ring_child.py) compared 32-bit native C with US MIPS across 240 cases. Two ROM presets and three synthetic presets cover fractional counters, repeated emissions, high-bit random values, live changes to coordinates and redirection of the payload pointer. The helpers are intercepted. All twelve call sites and their four provider slots were also checked against the ROM.
- The isolated and installed suites each passed 149 tests and detected 14 deliberate source mutations. Both project tool checks passed. The audit rechecked 11,375 unchanged shared files.
- The five-stage owner build, independent reference link and full ELF prediction agreed without exclusions. One production compile changed 636 bytes, including 620 in the target and eight each in the symbol and string tables. The other 1,454 objects, 5,947 named functions and 189,088 protected bytes stayed fixed. A follow-up dry run required no compiles.
- The production ELF SHA-256 is `21e2247a67c67bc6606530951d8e57225693a46a70926e248fc9edefa0574851`. The private qualification archive SHA-256 is `03f87907b7f95e46a27d12a6412b8c4d22f6a926d2c4dc7f8341e6edd076e381`.

**5,069 / 5,527 (91.71%)** now match overall, including **4,396 / 4,854 (90.56%)** in Game. There is zero address drift. Of the remaining 458 differences, 182 more matches reach 5,251.

The sampled PC output has empty bodies for the target, caller and four providers. The active PC build and gameplay behavior remain unverified. No host files, Release builds or saves changed.

## Next

Check `func_151990AC` in the same file. This second child emitter differs in 182 of 194 words. Its caller `func_15196B4C` and four helpers across eleven outgoing calls match retail. The private renderer candidate `func_15043384` remains uncredited.
