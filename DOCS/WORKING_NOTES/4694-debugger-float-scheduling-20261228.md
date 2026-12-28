# Debugger float scheduling - 2026-12-28

[drawDebuggerFloat](../../conker/src/debugger/debugger.c#L443) (func_16000F8C) now emits 42 of 46 instructions directly, up from 41 in [Note 4320](4320-debugger-float-20261226.md). The branch at +0x58 uses v0 as in the US image. No new offsets were guarded. This remains the only guarded Debugger function.

Unsigned in-place doubling discards the sign bit modulo 2^32. Both zero encodings therefore take the format path. Other exponent-zero values and all exponent-255 values still print NaN. The raw instruction at +0x54 is now addu v0,v0,v0. Its guard converts this to sll v0,v1,1 after the other three guards put the raw word in v1 and the mask in v0. A simple in-place left shift still produced the original five differences. The next search must recover the mask and shift lifetimes together without changing the 0x58-byte frame or the 13 relocations.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-debugger-float.py` with Unicorn, the production build and US image. It checks both raw and fitted instruction pairs, applies only the four recorded replacements and compares the linked Debugger section to the ROM.
- Raw and fitted code each passed 6,144 MIPS cases across row boundaries, both signs, all exponent fields and three fractions. The SDK32 harness passed 2,048 cases per profile at -O0, -O2 and -O3. Each rejected omission of the doubling step on negative zero. Formatting and drawing are modeled. Indirect reachability and live display remain unverified.
- The other 22 raw functions retained their bytes and relocations against e97d92714. All 770 native aliases are distinct. Existing unrelated IDO pointer warnings, native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
