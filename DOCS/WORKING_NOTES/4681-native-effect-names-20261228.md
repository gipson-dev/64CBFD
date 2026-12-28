# Native effect names - 2026-12-28

The opt-in [name header](../../conker/include/cbfd_function_names.h) mapped two pairs of Game functions to duplicate symbols. Each address now has a distinct native name. Existing callers using the address macros need no source changes.

| Address | Native name | Purpose |
| --- | --- | --- |
| func_1519D240 | integrateAttachmentParticleRing | Integrate active particles and retire expired entries |
| func_1519D454 | updateAttachmentParticleRing | Emit particles and apply owner displacement |
| func_1516A3F4 | updateGroundContactEffect | Refresh the floor height and damp motion |
| func_15192358 | updateGroundImpactBurstAndTrail | End a ground impact and emit its burst and trail |

The [native regression](../../scripts/verify-native-function-names.py) checks the layout and compiles all 758 aliases together. It also checks the exported symbols of the three actual SDK32 translation units. Both old collisions were independently reproduced. The 1CA420 unit retains legacy implicit declaration and missing return warnings. This is a symbol check, with no gameplay or hardware claim.

No retail source or guard changed. All 1,475 object hashes remained fixed and all 5,919 linked functions still match without drift. The 132 retained assembly entries passed the inventory audit. The 67,108,864-byte US ROM reproduced SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
