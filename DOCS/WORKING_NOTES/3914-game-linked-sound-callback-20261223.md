# Linked billboard sound callback

Recovered func_150D5124 in generated_100810.c. The aligned US scan found no direct call or literal entry pointer. The linked actor setup in Note 3913 builds the address with HI16 and LO16 relocation pairs. It passes the callback, linked payload and sound ID to func_1000FA64. The registration stores those values at record offsets 0x14, 0x18 and 0x1C. Cleanup in func_150D4C2C cancels all three IDs.

## Mixer interface

In init_EB00.c, func_10011624 invokes the registered callback at 0x1001187C with the record and six output pointers. The callback changes volume, cents and sound ID and leaves the other outputs alone. Returning zero skips removal. The actor must be live when coordinates are read even though the earlier 0x5B3 calculation checks the actor pointer.

The 0x5B3 path scales actor field 0x28 and applies state-dependent gain and cents. Sound 0x5BC selects 24,000 or 400 gain. Sound 0x5B4 selects 16,000 in state zero, or targets 12,000 in state one or when the signed global is at least five. Pitch rises by 256 per tick and falls by eight. Gain below 500 is silenced. Zero mixer volume stops any live handle and clears the output ID.

## Matching and verification

The raw 197-word body has the original 24-byte frame and 11 relocations. The 32 guards exchange v0 and v1 for gain and temporary values. Total guards now number 95,213. The two zero words after the end label in asm/100810.s remain slot padding. Changing only the symbol size from 796 to 788 bytes in frozen copies predicted the production object and ELF exactly. ELF SHA-256 is 47e4d27371ca50ee3a67cfa88074063b179e19cd8b83ee756423b4ec636a883d.

Private tests in conker/build/asm-3914-private compared retail, raw and padded MIPS over 2,048 cases. Half entered through the retail mixer block from 0x10011848 to the callback return at 0x10011884. The stop helper was modeled. Native 32-bit tests matched the 98,304-byte trace at -O0 and -O2 and caught two gain mutations at each level. Actual audio playback remains untested.

The other 1,474 objects, map, decompressed image and 189,088 Game data bytes stayed identical. All 5,859 converted slots match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 192 remain in assembly totaling 149,644 bytes with 55 frames for further review.
