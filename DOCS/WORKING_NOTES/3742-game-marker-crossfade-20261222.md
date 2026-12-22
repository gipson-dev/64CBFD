# Marker crossfade - 2026-12-22

func_151CB970 is update slot 5 in D_8008ACC8, verified at 0x8008ACDC. The dispatcher func_15154C90 uses the low nibble of resource byte 0x68. There are no direct calls to this callback.

The callback samples func_151CC1D4 and scales the distance from the lower bound to position the sprite vertically. Flag bit 0 enables a sine displacement. Reaching the phase limit clears that bit and restores the target position. Mode 2 shifts the result up 20 units. Resource 124 receives the complement of the truncated alpha byte. The accumulator then approaches 255 for the next update.

All 127 words and ten bindings match directly without guards. The 4,608 MIPS cases ran the linked dispatcher, sampler and retail sinf, checking both sample paths, clamping, phase completion, mode and opacity. The vertical coordinate used a tolerance of 0.00004 against an independent sine calculation. The rest of the resource and adjacent canaries were compared byte by byte. Native 32-bit checks passed 65,536 cases at each of -O0 and -O2 with controlled math and sample endpoints. Eight mutations failed at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,686 converted functions matched with zero address drift. Of these, 3,980 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
