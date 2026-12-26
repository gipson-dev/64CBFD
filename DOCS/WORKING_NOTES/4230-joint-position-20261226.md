# Actor joint position

Game `updateActorJointPosition` (`func_151D75C4`) emits all 88 words and seven relocations directly from C. This removes the six frame and spill guards from [Note 1146](1146-game-record-actor-position-conversion-20261008.md).

The binding at owner+0x40 holds the actor, identity, unsigned joint and signed callback selector. Initializing the record pointer before resolving the actor and binding restores the 48-byte frame. The record and binding survive the transform in stack slots 0x20 and 0x1C. The callback sets bit zero in the live flags after the transform and then reloads the signed selector. Only -1 skips dispatch.

## Verification

- `scripts/verify-joint-position.py` checks raw IDO bytes and relocations against the padded object, then compares the relocated streams with ROM offset 0x204A74. Tools commit `a186f715` skips the historical eight-byte frame adjustment when raw code already equals retail.
- Each stream passed 14,912 guest cases covering 85 reachable words and 1,404 missing-byte cases. The connected tests exercised seven actual joint mappings in 56 cases and the slot-zero caller in 160 cases. Synthetic tables exercise all byte values without assuming every index is valid in the retail data.
- Native tests ran 73,728 cases per optimization level (-O0, -O2, -O3) with undefined behavior checks enabled and strict aliasing disabled for the byte-backed fixture. Three negative controls at -O2 changed flag handling, the signed sentinel and identity gating. Secondary callbacks were modeled. Gameplay was not tested.
- All 1,475 production object hashes, the ELF, map, binary and progress rows were unchanged. All 5,919 linked C functions match and the inventory retains 132 assembly slots. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,581 of 5,919 (77.39%). Game has 3,979 of 5,246 (75.85%). The 1,338 remaining guarded functions use 93,503 rows.
