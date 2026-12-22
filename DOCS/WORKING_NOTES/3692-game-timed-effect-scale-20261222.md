# Timed effect scale - 2026-12-22

## Game slice 2062D0

func_151DA08C supplies callback selector 0x13 and copies the payload to actor offset 0x128. func_1513CFE4 uses the byte at offset 0x71 to dispatch through D_80089D60. Slot 19 at VA 0x80089DAC (ROM 0x22E86C) points to func_151DA6A8.

When flag bit 0 at offset 0x58 is set, the callback multiplies the scale at 0x138 by the multiplier at 0x13C once per elapsed tick. Repeated single-precision multiplications preserve rounding after each tick. The callback always returns 1. The surrounding dispatcher can still remove an expired record independently.

## Verification

IDO emitted 20 matching words and two relocations for D_800BE9E4. No new guard was needed. A clean private build used the repository headers. Baseline and candidate produced the same 1,033 warning diagnostics after normalizing line numbers and scratch filenames, including the existing header carriage-return warnings.

All 4,608 MIPS cases used the real dispatcher, tick counts from 0 through 31, both flag values, three lifetimes, four starting scales and six multipliers. Tests checked the entire 512-byte record and intercepted the release call on expiry. Two native 32-bit builds passed 131,072 calls and rejected 16 mutations. The elapsed tick count is assumed nonnegative, as required by the retail countdown.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The linked recount reached 5,629/5,629 exact with no drift. The 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or gameplay test was run.
