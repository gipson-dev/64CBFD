# 3165. Record motion and impact callback in `func_15191520`

December 16, 2026

`func_15191520` in `conker/src/game/generated_1BA1D0.c` now matches all **215 instructions directly from C**. It replaces a zero-return stub. The file now has 57 of 61 exact functions. No word checks, assembly substitutions or build settings were added.

The production recount gives **5,129 / 5,527 (92.80%)** overall and **4,456 / 4,854 (91.80%)** in Game. Init remains 492/492 and Debugger remains 181/181. Address drift is zero. Another 122 of the 398 differing functions would reach 5,251, the 95% threshold.

## What the callback does

`func_1513CFE4` checks the selector at record offset `0x70` and calls through `D_80089CB8` at `0x1513D058`. Slot 13 at `0x80089CEC` (US ROM `0x22E7AC`) points to this function. Returning zero requests removal. There are no direct callers.

The motion payload starts at `0x110`. The callback applies horizontal damping, averages old and new speeds, integrates vertical acceleration and translates both endpoints. It then scales the separation between the endpoints. The lower edge of the record is tested from its previous height to its new height.

| Outcome | Calls after the bounds check | Return |
| --- | --- | --- |
| Outside bounds | None | 0 |
| Height query misses | `func_15046C80` | 1 |
| Hit state 3 | Height query and `func_151DBCBC` | 0 |
| Other hit, odd random value | Height query, two random draws and `func_151D9B8C` | 0 |
| Other hit, even random value | Height query, one random draw and `func_151DAB58` | 0 |

The hit result at `0x148` uses the layout of `HeightResult71820`. It supplies the contact height, vertices at `0x14C` and state at `0x165`. The odd path uses unsigned remainder modulo 41 plus 80, giving 80 through 120 inclusive.

## Matching and verification

The earlier 216-word draft used a 136-byte frame and placed all seven calls one instruction late. Accessing the motion fields through their typed payload, keeping the query point local to its block and expressing the vertical update without two extra locals let IDO reuse the original calculations. The ordinary three-stage build reproduces the 128-byte frame, all 13 relocations and each call position.

- The compiler output and padded object match the US code at `0x15191520..0x1519187C`. Fifteen GNU links across five placements checked the raw, padded and independent reference forms. All 60 neighboring functions, owner pools and the prior guard ledger stayed fixed.
- The isolated and production builds agreed with the independent original-code link and full image prediction. All 682 changed bytes were accounted for, with 647 in the function and 35 in symbol and string tables. No exclusions or image growth were needed. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed fixed. Eight image mutation checks detected the changes.
- `tools/tests/test_game_record_impact.py` checks five motion inputs, seven service scenarios, two stack alignments and direct and dispatched entry. The 140 guest runs verify the full 384-byte record, helper arguments and removal result. They reached 214 words. Zero-based word 190 repeats the load in the likely branch delay slot at word 158. The taken branch continues at word 191 and the other path branches around the repeated load. The complete byte comparison includes it.
- Native C passed 35 cases at each of `-O0` and `-O2` with undefined-behavior checks. Five deliberate instruction changes were caught. Both isolated and installed suites passed 384 tests. The shared-tools audit checked 11,429 unchanged helpers and fixtures and preserved the dirty sibling checkout.

The sampled `64CBFDOGL` drawroot contains empty bodies for the callback and dispatcher. Its relationship to the active host build remains unverified. No host files, Release build or saves were changed. This work provides decompilation evidence only.

- Production ELF SHA-256 `1a12ea9be4037796b04de5b9753eff195b98ca07e6fa9319e81e90503b8575f0`
- Private evidence archive SHA-256 `c96870eb35a9c687cab180760b559922669a628b325c65774c01eb95c9b947cb`

## Next

`func_151B14AC` in `generated_1DD500.c` has a similar instruction sequence to [the tilted quad in Note 3163](3163-game-tilted-quad-match-20261216.md). Check slot 16 of the **vertex** table `D_80089E1C` and its view argument. The impact callback above uses the separate record-update table. The private ribbon draft remains uncredited.
