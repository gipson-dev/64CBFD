# 3197. Horizontal camera response, 2026-12-17

`func_1512B730` in `conker/src/game/generated_157840.c` matches the 248-word retail slot at ROM 0x158BE0. Twelve of 15 slots in the file now match. All 14 neighbors stayed byte-identical.

## Behavior and calling convention

The retail call at 0x1512AFA4 in `func_1512AD54` passes the actor, a pointer to its horizontal offset at +0x3EC, and an unused third argument. The caller saves the actor position pointer at stack offset 0x44 in the call delay slot. The caller remains a placeholder.

The function selects the camera direction from four transition records. Horizontal contact updates the offset from the camera preset. Without contact it decays by ten percent. The timer at +0x3F0 controls when the routine saves and restores the two camera settings. Retail restores them on the first call that begins the timer check at zero.

## Matching evidence

- IDO emitted 247 words. Of those, 206 needed no changes. The ledger adjusts 38 register assignments, one branch distance and two words scheduling the response store and branch. A copy of the shared timer load fills the active branch delay slot. The inactive path retains its own load. Both paths reach word 205 without reading the timer twice.
- The 14 relocations matched across ten links at five placements. Retail, raw and padded guest execution agreed across 3,072 cases, with 2,304 active and 768 inactive timer paths. Seven repeated instructions immediately after unconditional branches and their delay slots were unreachable. All other positions ran.
- GCC at -O0, -O2 and -O3 passed 3,072 cases each with the actor and four camera records checked byte for byte. Seven deliberately changed implementations failed.
- Private and production Make agreed with the predicted ELF. Of 822 changed bytes, 769 are in the function and 53 are metadata. Four symbols changed order. Their addresses and definitions stayed fixed. The target size changed from 12 to 992 bytes. The other 1,454 objects and 189,088 protected data bytes stayed identical.
- Both suites passed 468 tests. The shared audit checked 11,478 prior tools and fixtures. No PC-port, Release, save or gameplay changes were tested.

The production recount is 5,161 / 5,527 (93.38%) overall and 4,488 / 4,854 (92.46%) for Game, with zero drift. Another 90 matches reach 95%.

ELF SHA-256 `4c556e132dc539400c2e1890eefff2cba9d6469fe98067c0157c7886f7970d39`

Private evidence SHA-256 `1b82fcfbd5a8a08861f5e2167b6745cd9862270983aeb426261eb7702f0c5525`
