# Moving trail literals match without guards - 2026-12-24

The [moving trail](3423-game-moving-trail-match-20261219.md) uses five floats for sample spacing, payload values, opacity and angle. IDO emits the exact 20 bytes at offsets 0x64 through 0x74 in the compact read-only section. Binding the section at D_800A1B60 puts those loads at 0x800A1BC4 through 0x800A1BD4. The ten per-instruction guards were redundant. The C body, 440-byte frame and 347 instructions remain intact.

## Verification

Run `python3 -B scripts/verify-moving-trail.py` with the local US image, ELF, built object, Unicorn and SDK32 toolchain.

- The private compact and padded instructions matched and retained relocation order. All five literal pairs resolved correctly at six base addresses spanning the signed low-half carry. The constants matched the US bytes at 0x246684. The callback pointer remains at 0x22E3BC. The indirect caller remains unidentified.
- The installed guest callback passed 768 cases. Native SDK32 runs passed 768 cases each at O0, O2 and O3 with undefined behavior traps and rejected a changed sample threshold. Helpers were mocked. Live gameplay and hardware were untested.
- The private and production links agreed exactly. Relative to the previous ELF, only the symbol and string tables changed. Every symbol retained its name, address, size, binding, visibility and section. Make rebuilt one object. The other 1,474 objects, map, extracted binaries, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,116 word guards across 1,670 functions and 4,245 guard-free functions (71.77% of 5,915).
