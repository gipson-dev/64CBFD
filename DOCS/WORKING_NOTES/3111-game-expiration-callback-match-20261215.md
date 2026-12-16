# Game expiration callback `func_1519C9C4`

2026-12-15 · N474 · [Owner](../../conker/src/game/generated_1C2C60.c) · [Tests](../../tools/tests/test_game_expiring_effect.py)

The US slot from `0x1519C9C4` to `0x1519CD64` now matches all 232 words. The former return-zero stub differed in 231. This adds one match. The [three script commands](3110-game-script-effect-presets-match-20261215.md) and this callback now account for all four previously identified direct calls to [the constructor](3109-game-paired-effect-constructor-match-20261215.md).

## Behavior and interface

The [expiration dispatcher](../../conker/src/game/done/game_1765E0.c) matches all 45 words. For expired objects with a valid callback index, it calls through `D_8008A4C0` at `0x151492E8`. Slot 7 holds the callback address at `0x8008A4DC` in the linked image and US ROM offset `0x22EF9C`.

The callback takes a `struct260 *`. The existing type describes only the prefix. The pointer at offset `0x28` supplies the actor and its unique ID. The preset uses matrix 9, count 15 and flags 15. Its three blocks retain their existing sizes. Offset names mark fields whose meaning remains uncertain.

At `0x1519CD30` the callback requests eight extra bytes from `func_151994B8`, passing the unsigned bytes at offsets `0x0C` and `1` as priority and context. A null result ends the callback. On success it follows the new handle at offset `0x98` and copies eight bytes from the expiring object at offset `0x30` to the new payload at offset `0x158`. The caller supplies a valid extended object and actor. The original code has no null check for that actor.

## Build and verification

- IDO emitted all 232 instructions with a 328-byte frame. The local padding preserves the descriptor at stack offset `0x28`. The 57,604 existing guard rows stayed unchanged, including 1,386 for this owner.
- The [literal checker](../../tools/check_actor_ring_proximity_151987cc_pool.py) still accepts the original proximity profile. The new owner profile verifies two repeated float constants in former alignment space. It binds the compact offsets 4 and 8 to `D_800A8AFC` and `D_800A8B00` and clears the corresponding low addends exactly once. Both padders agreed. Fifteen GNU links checked all 62 relocations across five placements.
- Negative tests rejected all 128 individual pool bit changes, all 232 target word changes, a word from each of 68 neighbors, all 62 relocation mutations and both swapped profiles.
- The MIPS simulation and 32-bit native fixture compared 89 initialized fields across eight IDs and two allocation outcomes. The constructor fixture changed the source bytes before returning. The copy check covered the destination, source, length and adjacent bytes. Both the isolated and installed runs passed 161 tests and caught 16 deliberate mutations. The two tools environments agreed on 11,378 unchanged helpers and prior fixtures.
- The production build ran IDO once. The ELF matched the independent retail substitution link and full prediction without exclusions. Of 1694 changed bytes, 798 were callback code and 896 were symbol and string metadata. All 112 reordered symbol entries kept their addresses. The other 1,454 objects and 5,947 named functions stayed fixed. A subsequent dry run needed no compilation.
- Production ELF SHA-256 is `c33f3614606fc64557576af7f6be2d39e5158e09c79c04fceba1c86e12d90daa`. Private archive SHA-256 is `de1ce23caa27c923533208013f4209b163f77cf3a1e1ccb16811054159b527d7`.

The production recount gives **5,075 / 5,527 (91.82%)** overall and **4,402 / 4,854 (90.69%)** in Game. All 452 remaining differences are in Game. Address drift is zero. Another **176** matches reach 5,251.

The sampled PC output has empty bodies for the callback, constructor and dispatcher. Its active build provenance remains unverified. No host files, Release artifacts or saves changed.

## Next

`func_1519C56C` differs in 215 of 233 words in the same owner. The ROM and linked image place it in `D_80089E1C[26]` at `0x80089E84`. The original `func_1513DB00` uses the unsigned byte at offset `0x73` to select a callback. At `0x1513DC24` it passes the object and a sign-extended halfword. The dispatcher still differs. Verify its retail calling convention independently. All five outgoing calls lead to exact providers, including two calls to `memcpy`. No credit is assigned to this lead.
