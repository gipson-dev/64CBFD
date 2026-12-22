# Marker tint - 2026-12-22

func_15154C90 dispatches func_151CBC60 through slot 8 of D_8008ACC8 at 0x8008ACE8. There are no direct JAL sites. The sampler func_151CC1D4 supplies a clamped value. When this value changes the callback caches it and updates sprite height. Flag 2 independently enables a four-channel fade. At expiry the callback copies the target channels and clears only that flag.

The 349-word routine has a 24-byte frame and five relocation records. IDO emits the reciprocal of 35 at compact .rodata+0xD8. Its four bytes equal the retail float at D_800AAEBC. Two CSV entries bind the HI16 and LO16 pair to that address, removing the compact addend. The instruction sequence and register choices come directly from C. This routine counts toward the CSV-backed total.

The 4,608 MIPS cases exercised the linked dispatcher and both sampler paths, including repeated samples, timer expiry and fractional ticks. Tests compared 216 bytes covering the resource and surrounding canaries. Another 240 cases ran five call sites through the linked producer func_151C9F38, sprite submission and dispatcher with controlled allocation, copy and adjacent effect calls. Modes 0 through 3 came from commands 36, 35, 31 and 27 in func_151C9BA0. Mode 4 came through func_151C9DE8. Only the first of the two sprites used slot 8. The second used slot 0. Native 32-bit checks ran 65,536 cases at each of -O0 and -O2. Eight mutations failed at both settings.

The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,688 converted functions matched with zero address drift. Of these, 3,981 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.

## Open corner and ring builder

func_151CA6A0 remains assembly. The two JAL sites at 0x151C9C58 and 0x151C9DB8 belong to commands 35 and 36 in func_151C9BA0. Both pass alternate mode zero. The candidate submits four corners and twelve markers. It advances the angle by one twelfth of a turn even after an allocation failure.

The private candidate has the retail 248-byte frame, 267 words and 22 relocations. It passed 1,920 MIPS checks and all 65,536 allocation masks at each native optimization level. The words from +0x30C through +0x348 still differ in order. Check the placement of the constant 1 in v1 and the coordinate, size and resource stores before the ring loop. No new guards or conversion credit were assigned for this candidate.
