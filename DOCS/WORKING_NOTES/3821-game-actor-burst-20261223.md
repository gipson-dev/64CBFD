# Actor burst dispatch - 2026-12-23

The sole direct call at 150C4874 in func_150C44A4 passes a point in s5 and loads the channel and request from record bytes 0xC and 1. No aligned function pointer appeared in the extracted image.

func_151C36D8 shares the three submissions and packet layouts of [func_151C329C](3820-game-actor-impact-20261223.md). This variant uses count parameters 8 and 6, constants from 800AAA54 through 800AAA60, radius parameters 10 and 8, and a fixed header byte of 3. The first header short uses base 15 and range 10. The particle uses lifetime 4 through 8, extent 80 + 60 times the random fraction, and descriptor values 2 and 127 at offsets 0x1E and 0x20. The final effect still uses a separate lifetime draw from 6 through 12.

## Matching and verification

- IDO emits 269 words, 17 relocation bindings and the original 320-byte frame. Two guards adjust the private flag spill from 0x44 to 0x40. The other 42 cover temporary register choices and independent channel and request loads and stores. The total is 93,649 guards.
- Retail, raw and padded MIPS each passed 256 cases through the caller's channel load, call instruction and delay slot. Tests covered all byte values, unsigned remainders, all four flag combinations, helper order, initialized fields and the saved register and stack return. Controlled submissions changed the source position to verify that subsequent submissions reread it.
- Native builds at -O0 and -O2 each passed 256 cases and rejected changes to count, extent, flag and coordinate source.
- Production Make rebuilt one owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,770 converted functions matched with no address drift.
- All 541 original slots verified. The 281 remaining assembly entries span 235,400 bytes with 143 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
