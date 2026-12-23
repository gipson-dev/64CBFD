# Surface sprite emission - 2026-12-23

All six functions in generated_12FDD0.c are now in C. The US image has direct calls from func_1510558C at 0x1510563C, func_151C2F48 at 0x151C2FD4 and func_151D3480 at 0x151D3D38. No aligned literal function pointer was found. Both C declarations now agree on the signed 16-bit lifetime and two byte options. The two rebuilt caller objects matched their baselines.

The helper selects sprite 92 by default. Level 38 excludes material 2. Level 54 excludes material 9 and otherwise uses sprite 133 at 60% scale and half intensity. A lifetime of -1 selects 300 without setting the lifetime flag. The three random draws supply rotation and the low and high variant bits in order.

## Matching and verification

- Writing the flag bits separately recovered IDO's temporary registers. Keeping the three random draws in the call expression and returning the saved result recovered the final two spill locations. The host branch explicitly sequences the draws. All 134 words and nine relocation bindings match directly with a 144-byte frame. No guards were added or changed.
- Retail, raw and padded MIPS each passed 6,912 cases using the three actual call sites and delay slots with controlled arguments. The harness executed the retail material helper and simulated randomness and the sprite factory. It checked the assigned descriptor fields, call arguments, exclusions and allocation results. Unwritten descriptor bytes were excluded.
- Both 32-bit native builds passed 24,576 cases each at -O0 and -O2 and rejected four mutations. Adapted native regression harnesses for the map and expiration callers passed 180 and 450 cases per profile respectively.
- Production Make rebuilt the owner and both C callers. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,778 converted functions matched with no address drift.
- All 541 original slots verified. The 273 remaining assembly entries span 226,380 bytes with 135 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
