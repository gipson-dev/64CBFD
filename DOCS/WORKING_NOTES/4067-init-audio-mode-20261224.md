# Packed audio mode matches without guards - 2026-12-24

The [packed audio callback](629-init-packed-audio-state-transition-match-20261001.md) now stores the low seven bits of the incoming state in `oldMode` before checking the level. Comparing that local with D_80041F08 places t2 first in the BEQL at +0x12C. The callback ABI, first-entry setup and handling of active channels are unchanged.

The only difference in 14,608 bytes of compiler text was 0x504A0027 becoming 0x51420027. Symbols and relocations matched the previous build. The private object passed the Init assembly processor and padding step without the guard and matched the production object.

## Verification

Run `python3 -B scripts/verify-audio-mode.py` with the local US image, ELF, Unicorn and 32-bit toolchain. The verifier uses paths relative to conker for IDO.

- All 120 instructions matched the linked and retail bytes. The aligned scan found a single callback address at ROM 0x2B2AC and no direct JAL. The linked entry at 0x8002B2AC matched retail.
- Guest and native tests checked 1,620 cases each for return state and ordered helper arguments. Guest tests also checked stack and s0 restoration. At O0, O2 and O3, native tests rejected both the wrong level and a truncated mode mask. Helpers were modeled. No audio playback, gameplay or hardware tests were run.
- Make rebuilt init_B1B0.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,164 word guards across 1,681 functions and 4,234 guard-free functions (71.58% of 5,915).
