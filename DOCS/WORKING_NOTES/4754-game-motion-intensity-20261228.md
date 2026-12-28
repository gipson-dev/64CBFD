# Game motion intensity - 2026-12-28

[setMotionTargetIntensity](../../conker/src/game/generated_FA360.c#L304)
(func_150CDB6C, ROM 0xFB01C through 0xFB05F) accepts an intensity from
0 through 255. When D_80088870 is present, the helper scales the input by
D_800A07A4 and writes the float at offset 0x2C. The caller func_150C851C
passes the same intensity to the helper before randomizing ten targets.

Testing the global before advancing a local cursor by 0x28 recovers the
retail v1 calculation and store at 4(v1). IDO emits all 16 instructions
including the return delay slot. The seventeenth word is alignment.
All four relocations match. This retires all seven guards from Note 045.

## Verification

Run python3 -B scripts/verify-motion-intensity.py under WSL after building.

- The verifier checks the caller through its JAL delay slot and the full
  helper slot against the US image. The MIPS run starts at the caller and
  stops on return to 0x150C855C. Its 1,560 cases include all valid inputs,
  signed bounds, null and live destinations and three test scales.
- SDK32 passed 1,548 cases per profile at -O0, -O2 and -O3. Each profile
  rejected a wrong destination and two interval mutations. The native
  inventory verified 826 aliases. No live gameplay was exercised.
- Only this function changed among five raw functions. Independent and
  production builds agreed. One object and the ELF changed only in this
  function's symbol size, from 60 to 64 bytes. All 20,292 symbol addresses,
  1,474 other objects, the map, binary, progress CSV and Make plan stayed
  identical.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
