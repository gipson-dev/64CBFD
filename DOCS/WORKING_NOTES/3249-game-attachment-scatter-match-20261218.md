# 3249 - Attachment scatter

Recovered `func_150C1A40` in `generated_EEE70.c`. Entry 7 of `D_8008A0B4` at 0x8008A0EC contains the callback address followed by -1. This selects the direct callback path in `func_15141A7C` at 0x15141B58. The dispatcher passes the actor and context and clears the third argument in the delay slot.

Without a matrix bank the callback exits. The existing attachment helper maps sides 1 and 2 to commands 0x18 and 0x15. The callback submits two effects at ground level, then makes five to twelve particle requests. Each successful allocation receives the actor's current ground height at offset 0x170. The second effect truncates ground height before adding two.

## Verification

- IDO emitted a 304-byte frame and 253 instructions. After symbol resolution 249 words match directly. Four expected-word guards exchange f16 and f18 for two independent position loads and products. Their sums use the same register pair. Ten relocation guards bind five constants verified at ROM offset 0x244CD0.
- All 26 relocations agreed across five pairs of links. Three neighboring functions in the padded object remained unchanged.
- The 128 guest cases exercised all 253 instructions through the linked indirect call. Retail, compact, padded and linked code agreed with modeled helpers. The 32-bit native harness passed at -O0, -O2 and -O3 and detected six mutations. Tests use finite inputs and the two defined selectors.
- Private and production Make matched the independent prediction across 1,455 objects. Eight symbol entries changed order. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `4b5d1080bd36544fcb9a52ebbcc7939eae6f6f667653223736a96921801f567e`.
- The sibling port already lists the 0x3F4-byte slot. No port changes, gameplay tests or hardware tests were made.

The recount gives 5,213 / 5,527 overall (94.32%) and 4,540 / 4,854 Game (93.53%). Another 38 matches reach 5,251.
