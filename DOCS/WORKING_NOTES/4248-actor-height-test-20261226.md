# Actor height test

The effect updater `func_15158D2C` passes the owner and classification byte to `checkActorHeightClass` (`func_15159084`). Its result sets class0 and determines which secondary tests run. Classes 2 and 3 bypass the height test. Other classes pass at the reference height (-10000) with both mask bits clear, below the current Y coordinate, or with a nonzero marker.

Reading the fields through the existing `struct127` restores the compiler's floating equality operand order at +0x44. All 39 words and two relocation sites now match without the [previous guard](680-game-resource-release-family-and-height-predicate-match-20261002.md). The [renderer pool check](https://github.com/gipson-dev/64CBFD-Tools/commit/a734b677e8729425731f037857264eba73131cfb) accepts both known object forms and rejected changes to neighboring text, the predicate, read-only data and relocations.

## Verification

- `python3 -B scripts/verify-actor-height-test.py` checks fresh compiler output and linked Game code and data against retail.
- Unicorn ran 1,440 direct cases and 1,440 through the effect updater with rule dispatch disabled and the separate actor-type helper stubbed. Tests checked the actor and the complete effect record. The 38 reachable words executed. Both branches to +0x68 load Y in their delay slots, skipping the duplicate load at +0x64.
- Native 32-bit tests passed 409,600 cases each at -O0, -O2 and -O3. Four mutations to the flag mask, height comparison, class gate and marker failed as expected.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 4,000 of 5,246 direct matches (76.25%). Overall, 4,602 of 5,919 match directly (77.75%). The remaining 1,317 guarded functions use 93,108 rows.
