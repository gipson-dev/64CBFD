# Effect profile construction - 2026-12-23

All eight direct Game calls to func_15165628 come from func_15164F0C. The preset selector uses the jump table at 0x800A6B38. Preset 7 takes the first physical case. Presets 5 and 6 take the last two cases and copy 24 additional bytes to the returned effect at 0x108 on success. The decompressed image contains no literal pointer to func_15165628.

The constructor rejects either zero scale. It divides 1.0 by each scale and multiplies four three-component channels by each reciprocal. The second set exchanges channels 0 and 1 and channels 2 and 3. The 160-byte payload includes the original 60-byte profile and a cleared final float. The allocator receives a 56-byte descriptor with the two padding bytes left untouched, as in retail. Field names describe inferred roles.

## Verification

The IDO build matches all 173 words and both call relocations directly. Testing the scales with logical negation recovered the distinct floating zero used to clear the descriptor. No new guard or compiler flag was required.

Retail, raw C output and padded MIPS each passed 512 direct cases and 128 full preset calls in Unicorn, covering the eight call sites, scale rejection, allocation failure, successful payloads and both optional copies. The real func_15164780 ran with modeled allocation and memcpy. Native 32-bit tests reproduced the 512 direct outcomes and payloads under -O0 and -O2. Both detected mutations to the channel swap, reciprocal and final float. Gameplay was not tested.

The scoped Make rebuild preserved all 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes. All 5,877 converted functions match. The independent 67,108,864-byte US ROM comparison passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 174 remain in assembly totaling 134,184 bytes with 38 frames awaiting review.
