# Game attachment particle ring - 2026-12-28

[integrateAttachmentParticleRing](../../conker/src/game/generated_1CA420.c#L196) (func_1519D240) emits all 133 words and four relocations directly from C. This retires the eight guards described in [Note 2972](2972-game-attachment-ring-updater-match-20261210.md).

The front index comparison reads the signed controller byte after the increment. The position copy uses the same [three-float point](../../conker/include/effect_point_1519d030.h) in the controller and the attachment particle. The [factory](../../conker/src/game/generated_174BF0.c#L151) now initializes position.v so the updater can copy a compatible object. The point still occupies 12 bytes at controller offset 0x54 and the first optional field still starts at 0x60. The 160-byte controller and 36-byte particle remain separate in the allocation.

## Verification

- [The regression](../../scripts/verify-attachment-particle-ring.py) checks both the updater and the 115-word factory against raw IDO, fitted objects, linked code and the prepared US image. The callback pointer at 0x8008A20C and all 100 dispatcher words match.
- The guest model passed 5,613 cases and reached all 132 reachable updater instructions. The original duplicate load at 0x1519D278 remains unreachable. Another 884 dispatcher cases checked the observed calls and memory.
- The native 32-bit factory, dispatcher and updater passed 6,129 cases per profile at -O0, -O2 and -O3 with strict aliasing, LTO and UBSan traps. This includes 4,490 copy-only floating-point status checks. Five altered implementations failed as expected. No gameplay or hardware tests ran.
- Recompiling both files from 3324b5246 confirmed the other 33 raw functions were unchanged. Only words 96, 116 through 121 and 123 changed in the updater. The factory file emitted the same seven pre-existing pointer warnings.
- The independently predicted objects and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
