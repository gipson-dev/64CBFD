# Game particle render flags

[emitRandomCompanionParticle](../../conker/src/game/generated_E2DA0.c#L262) (func_150B5E34) builds a square particle and returns its allocation result. Naming the second random flag before the first in the declarations places the first draw's spill at sp+0x20. The first draw still selects 0x40 and the second selects 0x80.

[emitSelectedSprayParticle](../../conker/src/game_2062D0.c#L1459) (func_151DC034) uses the selector to choose a style and an optional 0x800000 bit. It draws 0x80 first and 0x40 second. Both functions now express 0xC200 as separate 0x200, 0x4000 and 0x8000 flags. IDO recovers the original register schedule and each function drops all 21 guards.

| Function | IDO words | Frame | Relocations |
| --- | ---: | ---: | ---: |
| func_150B5E34 | 115 | 152 | 5 |
| func_151DC034 | 139 | 160 | 9 |

## Verification

The [particle regression](../../scripts/verify-particle-render-flags.py) compares the raw instructions and relocation targets with the fitted objects, binds the code independently and checks the linked ELF against the US image.

- The companion passed 632 MIPS cases plus 512 calls through the two complete parent routines. The native test passed 1,024 cases at each optimization level and rejected 11 mutations. It compares the 98 initialized bytes of the 112-byte packet.
- The spray passed 104 MIPS cases comparing all 112 bytes including the untouched padding. The harness checks all 13 styles, all four random flag combinations and two channel values. The native fixture supplies a three-float vector at the default motion symbol and synthetic selector tables. It passed 52 cases and rejected three mutations per profile.
- The directional impact caller passed 120 guest cases and 120 native cases per profile. Both SDK32 particle tests used UBSan at -O0, -O2 and -O3. External providers are modeled. No gameplay or physical hardware run was performed.
- All 1,475 object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C routines match without drift. The audit retained 132 assembly entries. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

85,797 guard rows remain across 965 Game, 56 Init and one Debugger function. Compiler-only matches total 4,281 Game, 436 Init and 180 Debugger.
