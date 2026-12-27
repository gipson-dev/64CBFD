# Scene node resources and opacity

Both functions now match directly in generated_5D2C0.c with the existing IDO profile.

| Function | Direct words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| initializeSceneNodeResources (func_1502FFD8) | 96 / 96 | 7 | 12 |
| updateAttachedNodeOpacity (func_150333A8) | 38 / 38 | 4 | 7 |

The [resource initializer](1239-game-complete-node-resource-initializer-byte-match-20261011.md) masks the actor mode before calculating the loaded span. This places the actor reload and mask in their retail delay slots. The call at 0x15030D08 and both loader paths are unchanged.

The [attachment callback](692-game-attachment-state-updater-match-20261002.md) occupies slot 22 of D_800841C0. Testing for a non-sentinel reference and a height strictly below reference + 300 restores the original branch direction. Reading the reference field directly gives IDO the retail floating comparison order. Equality at the threshold, the -10000 sentinel and unordered comparisons all produce alpha 255 on the opacity path.

## Verification

Run `python3 -B scripts/verify-scene-node-resources.py` from the repository root under WSL with Unicorn installed. The [verifier](../../scripts/verify-scene-node-resources.py) checks fresh compiler output and relocations against the production object and compares both linked slots with retail.

- The resource oracle ran 10,112 cases with modeled loaders, allocations, copies and rollback. It reached 95 words. Word 38 is an unreachable duplicate load. The native harness ran 12,802 cases per profile.
- Slot 22 passed 144 guest cases and 144 native cases at each optimization level, covering mode bypass, removal, optional attachment clearing, the sentinel, threshold and NaNs. Both harnesses passed at -O0, -O2 and -O3. Four deliberate mutations were detected. No gameplay or hardware tests ran.
- The private 40-function object and independently linked ELF matched the baseline byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The remaining 90,111 guard rows cover 1,074 Game, 57 Init and one Debugger function.
