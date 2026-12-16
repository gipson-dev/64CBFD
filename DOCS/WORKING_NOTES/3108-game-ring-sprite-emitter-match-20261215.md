# 3108. Ring sprite emitter, 2026-12-15

`func_151990AC` in [generated_1C2C60.c](../../conker/src/game/generated_1C2C60.c) emits **194 of 194 words directly from C** with the existing IDO profile. It occupies `0x151990AC..0x151993B4` (end exclusive), starting at US ROM offset `0x1C655C`. The old empty body and padding differed in 182 positions. The conversion totals and instruction guard ledger are unchanged.

## What the second emitter does

The ring update calls this helper at `0x15196DD4` with the owner and transformed endpoint when the second emission counter exceeds one. It captures the payload and selects a 24-byte preset using the byte at offset `0x80`. The [first emitter](3107-game-ring-child-emitter-match-20261215.md) uses a separate counter and preset table.

The sprite packet starts with the owner's initial coordinates truncated to integers. Each iteration samples speed and two angles, computes a position around the live endpoint and scales its displacement from the current owner position. Velocity is truncated toward zero before each halfword store. Three unsigned remainder operations choose vertical acceleration, the fade step and a single size shared by height and width. The routine submits the packet to `func_15167D84`, decrements the captured payload's counter at `0x88` and repeats while the counter exceeds one.

The recipient copies 56 bytes into the particle at offset `0x10`. The packet layout follows that copy and the fields used by `func_15167E0C`. The C preserves unwritten bytes.

## Verification

- The 208-byte frame and all 15 relocation sites match. Both padders reproduced the target. Fifteen GNU links at five placements checked both data addresses and the four helper symbols. All 383 words of the caller and every helper slot match retail.
- Requalified the [owner manifest](../../tools/experiments/game_particle_ring_state_15199a10_owner.json) against all 69 functions. All 68 neighboring bodies and their relative relocations stayed fixed. The literal binder rejected 407 invalid inputs covering 128 pool bits, 194 target words, 68 neighbors, 15 relocations and two swapped profiles.
- The [sprite test](../../tools/tests/test_game_ring_sprite.py) uses two ROM presets and three synthetic presets. Native 32-bit C agreed with the retail MIPS instructions in 240 cases. The test checks the texture pointer, 25 initialized fields, call arguments, order and counter. Callbacks change owner and endpoint coordinates, redirect the payload and modify the packet between iterations. The [first emitter test](../../tools/tests/test_game_ring_child.py) shares the execution loop and retained its own 240 cases.
- Both the isolated and installed suites passed 152 tests. Each detected 16 deliberate changes to the sprite routine. Both tool checks passed and the audit rechecked 11,375 unchanged shared files.
- The ordinary production build, independent reference link and complete image prediction agreed. The 582 changed bytes consist of 580 target bytes and two symbol-size bytes. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed fixed. The next dry run required zero compiles.
- Production ELF SHA-256 is `5d4c2660c8457d43e12ab8cc2cb309db540dc1a3d2552bea17664e09210c837d`. Private qualification archive SHA-256 is `f28a079338d7a7481a7a575be7e3b868b75f9540569d519e6526881d6b2977ef`.

The production count is **5,070 / 5,527 (91.73%)** overall and **4,397 / 4,854 (90.59%)** in Game. There is zero address drift and 457 differences remain. Another **181** matches reach 5,251.

The tests intercept the providers. No gameplay or hardware result is claimed. The sampled PC output contains empty bodies for the target, caller and four providers. Its use by the active PC build remains unverified. Host files, Release artifacts and saves stayed untouched.

## Next

`func_151994B8` differs in 219 of 223 words in the same file. Its four providers match retail. The four callers remain unmatched, so verify their original call windows at `0x1506F50C`, `0x1506F8A8`, `0x15070C00` and `0x1519CD30`. The first three set the arguments to `(0, sp+0x1C, 255, 0)` and return without modifying `v0`. The fourth passes `(8, sp+0x28, owner[0x0C], owner[1])`, checks `v0` for zero and loads a pointer at return offset `0x98` on success. This supports a pointer return. Recheck the descriptor and callback types before changing the interface. No credit has been added for that function or the private `func_15043384` candidate.
