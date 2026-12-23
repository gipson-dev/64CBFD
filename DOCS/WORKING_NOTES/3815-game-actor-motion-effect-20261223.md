# Actor motion effect - 2026-12-23

The only aligned direct Game call to func_150D8B88 is at 15066520 in func_15065A5C. It sets commandState->padD before passing the actor to the existing void(struct127 *) interface. An aligned scan of the extracted reference found no literal function pointer. The routine lives in generated_105FC0.c.

The effect needs an attached actor state at entry. The first helper raises the actor position by 20 units and the routine initializes both position samples from it. The second helper fills a motion vector. The signed random remainder can select 437 as well as 438 or 439. After requesting the sound, the routine reads the actor state again and clears the low flag only when the state still exists and byte 0x84 is nonzero.

The allocator uses a 28-byte request, 50 entries of 36 bytes and an 80-byte payload. A successful allocation copies the payload to the pointer at offset 0x98. The request and payload names describe observed usage. Unidentified fields retain offset names. The existing helper declarations use the project's 32-bit pointer convention.

## Verification

- Initializing ticks before flags resolved the last two independent stores. All 127 words and 11 relocation bindings match directly from C. The padded object matches the previous assembly owner and the 93,532 guard rows remain unchanged.
- Retail, raw compiler and padded MIPS versions passed 252 cases each. The harness executed the position helper, the motion wrapper and memcpy with controlled scene, vector, random, sound and allocation calls. It checked signed extremes, state loss during sound creation, allocation failure, copied bytes and adjacent sentinels.
- Native 32-bit builds at -O0 and -O2 passed 65,536 cases each. Both rejected changes to the signed remainder, entry count and flag update.
- The production build compiled only the changed owner with Makefile and CSV timestamps ignored. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,764 converted functions matched with zero drift.
- The 541 original slots verified. The remaining 287 assembly entries span 240,540 bytes and include 149 Game frames for further review. The complete US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host-port or gameplay test was run.
