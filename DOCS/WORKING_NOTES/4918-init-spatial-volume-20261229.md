# Init spatial volume

[updateChannel62DistanceVolume](../../conker/src/init_B1B0.c#L645) (func_1000C7E8) now emits 61 of 83 words directly. [Note 605](605-init-spatial-volume-callback-match-20260930.md) recorded 33 matching slot words including the padding NOP.

Capture D_8002C238 once after selecting the active state. Both the distance calculation and upper clamp use this ceiling. IDO now emits the original branch distances, all 11 relocation positions and the final return delay slot. The remaining 22 guards cover the incoming float home and floating-point register and instruction choices. No new guard offsets were introduced.

## Verification

The [regression](../../scripts/verify-spatial-volume.py) rebuilds the preprocessed source and checks every guard, the complete fitted slot and the callback pointer at ROM 0x2B45C. An aligned ROM scan found that pointer and no direct J or JAL to this entry. The test enters the callback directly. Each guest image passed 1,728 fixtures checking the active state, return value and ordered helper arguments. Native 32-bit C passed the same fixture set at -O0, -O2 and -O3. Fixtures cover resource presence, the mode 0x31 setup path, distance boundaries and fractional coordinates. Sound services are modeled. Playback and gameplay were not tested.

The raw function grew from 328 to 332 bytes because the compiler now emits the final NOP. All 49 neighboring raw functions are unchanged. The private object and ELF each differed by one byte in the target symbol size field, from 0x148 to 0x14C. Predicting that change alone reproduced both files exactly. Production matched those predictions and preserved all 1,474 other object hashes, the map, linked binary and progress CSV. All 5,919 linked functions match and the full 67,108,864-byte US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The host entry needs no ABI change.

The next build comparison must use the new ELF and init_B1B0 object hash. Secondary sound, Debugger float, assembly inventory and native name checks passed.
