# Trail emitter modes - 2026-12-22

func_15134E48 dispatches through D_80089B38. Slot 5 at 0x80089B4C calls func_15137E60 in game_161520.c for mode 0. Slot 6 at 0x80089B50 calls func_151C5E74 in generated_1F2730.c for mode 1.

Both callbacks pass four vectors, elapsed time and the trail record to func_15137F30. They forward the interpolated position, velocity, angle, signed lifetime, alpha and scale to func_151D9014 along with two unsigned trail bytes at offsets 0xC and 1. Only the mode instruction differs. Each C body matches 52 words with two call relocations and no guard. The existing secondary build for func_15138BC0 remains in place.

The MIPS harness exercised 1,024 samples per mode through the dispatcher and linked interpolation code. It supplied fixed transform outputs and controlled low words for the 64-bit RNG, then checked all 16 arguments at the submission boundary. Native 32-bit tests covered every pair of trail bytes at two optimization levels for 262,144 calls and rejected 32 mutations.

The combined production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,647 converted functions matched with zero address drift. Of these, 3,941 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
