# 3293 - View limit

Retail `func_1510FEA0` calls `func_151108C4` at 0x1511021C with x, y, z and angle in F12, F14, A2 and A3. The integer result limits the view callback. Zero skips it. The caller still needs recovery. Scene 11 queries actor 24 first and queries 46 only when the first result is exactly one.

## Match evidence

The function occupies 270 words at ROM 0x13DD74 with a 32-byte frame. Two guarded instructions load 320 into v1 and copy it into v0 in the delay slot. The object now uses jtbl_800A2E00_game as its read-only data base. All 66 targets and six following constants agree with retail. Three separate low-half relocation corrections in `func_15111858` preserve the four-byte gap at D_800A2F20 pending recovery of `func_15110CFC`. Recheck those corrections when restoring that constant. Five layouts verified 22 external relocation sites. All 33 neighboring functions retained their linked bytes.

Retail, raw C, padded C and private Make each passed 646 cases covering 266 words. Words 69, 93, 101 and 187 were unvisited. The tests simulate the query provider and check its arguments and order. Native tests passed at -O0, -O2 and -O3 and caught four mutations at -O2.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `d6d4f30c94a715c5054c4925149f6986079e6f6efe6d5ab2421c66a787cd4496`.
