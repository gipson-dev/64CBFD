# Game cyclic weights

[buildCyclicWeightProfiles](../../conker/src/game/generated_B3020.c#L2820) (func_1508BC20) now emits the full 189-word slot in the normal IDO profile. Making the step volatile keeps the division and store ahead of the row check, including when the signed count is nonpositive. The scratch array now starts at sp+0x50 and the step at sp+0x6C in the 136-byte frame. The single-line scratch loop preserves IDO's byte clear order.

## Remaining differences

The previous [Note 1601](1601-cyclic-weight-profiles-complete-match-20261019.md) recipe inserted an early return-address load and checked the entire shorter body. IDO now emits that load directly. All six relocations and 185 of 189 words are exact. Two guards move the floating count spill and reload from sp+0x44 to sp+0x48. Two exchange the scratch cursor setup and step reload. This removes 28 modifying rows and 156 check-only rows. The new verifier checks the full raw digest separately. The function still counts as guarded.

## Verification

Run `python3 -B scripts/verify-cyclic-weights.py` in WSL after building US. Both raw and fitted code passed 200 guest cases each across two stack phases, including public write order. Each passed 30 cases connected to the retail RNG and 12 windows starting at the call at 0x15089C74 through the next mode read. These comparisons cover public results and calls. The raw private spill location differs.

The RNG can return exactly 1.0. At count 16, the legacy routine can access scratch index 16. The guest replay covers this endpoint with two initial memory patterns. Native tests deliberately exclude out-of-bounds cases. Each of O0, O2, O3 and O2 with UBSan passed 88 safe cases. Three mutations failed as expected. Gameplay was not tested.

The private 73-function object and independent ELF matched the baseline. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. Assembly retention and the Debugger regression passed. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
