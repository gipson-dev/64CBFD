# Color transition - 2026-12-22

func_1502EA98 enters color transition phase 6. If the previous phase was 6 or 7, both branches land at 0x1502EAEC and preserve the current color, intensity and step. Otherwise the routine packs the four components into an ARGB word, sets the starting intensity to 0 or 255 and stores the low byte of the step. The adjacent func_1502EAFC updates the intensity.

All 25 words match directly from C with no relocations. The declarations in five C callers now use full-width components and step, consistent with the register shifts and stack word loads. All six rebuilt objects matched their prior versions.

The MIPS harness ran 28,672 cases using direct entry and the call instructions and delay slots at 0x150B5544, 0x150ECBE8, 0x150EF714, 0x150F2E28, 0x150F72D8 and 0x150FD5B8. It checked the entire 256-byte test buffer across all phase values, including the transition from 7 to 6. Native 32-bit tests ran 65,536 inputs at each of -O0 and -O2 and rejected eight mutations at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,671 converted functions matched with zero address drift. Of these, 3,965 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
