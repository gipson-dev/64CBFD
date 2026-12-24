# Paired trail emitters - 2026-12-23

func_15134E48 samples the joint-relative trail endpoints and dispatches through D_80089B38. Slot 0 at 0x80089B38 points to func_151AA6D8. Slot 2 at 0x80089B40 points to func_150EA11C. Each has one US image pointer and no direct Game JAL. Both callbacks accept two positions, two velocity pointers, elapsed time and the trail record. They ignore the velocity arguments.

The functions share game/trail_particle.inc and the dispatcher types in game/trail.h. Each owner retains its own eight float references, starting at D_800A8FAC and D_800A1418 respectively. The values agree but the addresses account for all 16 differing instruction words.

The position starts at A and advances by elapsed time times the scaled difference from A to B. Eight integer and six floating-point draws set orientation flags, size, channel intensity, scale, two parameter groups and angle. A successful func_151303BC allocation receives 40 bytes at +0xA8. The last four payload bytes are copied without being initialized by retail. Their meaning remains unknown.

## Verification

Both 184-byte frames, all 221 words and all 32 bindings per callback match without guards. Retail, raw IDO and padded MIPS each passed 1,024 direct and 1,024 dispatcher cases per callback. The tests modeled random draws, allocation, copying and joint transforms. Direct tests verified two stack fill patterns survived in the final payload word. Native -O0 and -O2 tests compared initialized fields and copy behavior and rejected mutations to scale, flags and destination. No gameplay test was performed.

Production Make rebuilt both owners and the dispatcher, including its separate actor effects unit. All 1,475 objects, ELF, map, decompressed images and 189,088 protected Game bytes remained identical. All 5,884 converted functions match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Remaining assembly covers 167 slots and 126,748 bytes with 32 frames to review.

## Next emitter pair

Check func_151AB3A4 and func_150EA5CC in the same owners. Their pointers are slots 3 and 7 of D_80089A70 in func_151342BC. They each occupy 788 bytes but 101 linked words differ. Check the arithmetic and store order separately.
