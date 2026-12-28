# Game tagged dynamics - 2026-12-28

[createTaggedDynamicsEffect](../../conker/src/game/generated_1B7870.c#L44) (func_1518A3C0) now emits all 141 words and nine relocation sites directly. Grouping the dynamics assignments before descriptor initialization and moving the first color byte next to the other color bytes removed all 33 guards in fff2447ae.

[verify-tagged-dynamics.py](../../scripts/verify-tagged-dynamics.py) passed 496 guest cases, 28 connected caller cases and 1,024 native cases per profile at -O0, -O2 and -O3. The ledger fell from 82,742 to 82,709 rows across 965 guarded functions. All 5,919 linked functions and the US ROM still matched.
