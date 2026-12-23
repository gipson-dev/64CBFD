# Actor slot exchange

func_1508E89C in generated_B3020.c calls func_15062800 at 0x1508EA84 with the source actor first and the destination second. The caller now uses a forward declaration of struct struct127. Its padded object remains identical. No other direct Game call or aligned pointer literal was found in the decompressed image.

## Slot and actor state

After func_15146508, three bcopy calls exchange the 812-byte actor records. Both slots regain their indices, one-based IDs and original pointers at offset 0x144. Only the destination retains a camera. Its camera references the transferred object at 0x31C. The routine also clears byte 0x197 of that object, releases optional resources at 0x2D4 and calls func_150615DC on the destination.

The scan updates one-based references in active actors other than the swapped pair. It examines exactly 25 slots. The destination's 100-based link, when present, updates the linked actor's reverse reference before func_150627D4 runs.

## Verification

- IDO produced 177 words, 15 relocations and an 888-byte frame. The 47 added guards cover 11 words exchanging v0 and v1, 32 stack loads and stores for four slot values across calls, and four words for the stride and loop limit. Each change was checked against its register or stack mapping. A stale expected instruction failed. The total is 94,409 guarded words.
- MIPS tests entered the real call with prepared registers for all 600 ordered pairs of distinct slots. Retail, raw C and padded code ran the original bcopy. Five other helper functions were intercepted to check call order and arguments. An independent model verified all 26 actor records including the extra slot, the camera and attachment buffers, stack restoration and saved registers.
- Native 32-bit -O0 and -O2 tests matched the retail field traces for all pairs, checked pointer relationships and detected mutations of the loop limit, link threshold and remapping direction. These fixtures do not validate helper internals or live gameplay.
- Production rebuilt both owners. All 1,475 objects, ELF, map, decompressed image and 189,088 protected data bytes stayed identical. Only the exchange routine changed language. All 5,845 converted functions match. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The 541-slot inventory leaves 206 routines in assembly totaling 167,764 bytes and 70 frames for review.
