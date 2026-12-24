# Actor floor and wall response - 2026-12-23

Converted func_15058898 in conker/src/game_83300.c. The four direct calls at 0x150541A4, 0x150554F4, 0x150591E4 and 0x150C32C8 pass an actor and the previous Y coordinate in the first two integer argument registers. The second argument is a float carried as raw bits under o32.

The initial triangle cache check uses the owner's flags only for encoded owner 100. The wall test uses the encoded owner's flags for nonzero owners except actor type 0x9A. The two flag symbols address the same field with a bias of 100 actor strides. After a wall correction the function can clear a pending response, reflect the heading, damp speed, retarget and submit an event. It rechecks floor height at the corrected position. The fall action uses a strict comparison against the previous floor minus eight times the stored threshold.

## Verification

- IDO produced 388 words with a 0x80 frame and 36 relocations. Of 387 retail words, 360 match directly after aligning around one redundant flag copy. The 28 expected-word guards cover six branch displacements, eight stationary-test schedule words, ten stack locations, three flag-use adjustments and one omitted copy. The complete padded object is byte-identical. All 86 other raw C definitions retain their instructions and relocations.
- scripts/verify-15058898-floor.py ran 5,280 cases each against retail, unpatched IDO and linked code. Execution begins at each caller's jump and includes its delay slot. Ten helper endpoints are simulated. Checks cover the actor record, query arguments, helper order, stationary comparisons, owner selection, cache misses, bounce and fall paths. Three mutations of the wall mask, cache bit and fall shift were rejected.
- The private 32-bit C harness passed 256 combinations at each of -O0, -O2 and -O3 and rejected three incorrect C controls. These checks do not establish gameplay acceptance.
- Targeted production Make reproduced all 1,475 objects, the ELF, link map, both binaries and 189,088 protected bytes. Only the target language changed in the progress CSVs. Independent US ROM reconstruction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,897 converted functions match after linking. There are 95,762 guard rows and 4,108 guard-free functions. The inventory has 154 assembly slots (113,152 bytes) and 17 Game frames left for review. No host-port source change.
