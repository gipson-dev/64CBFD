# Assembly inventory at ef2126c6 - 2026-12-22

The [per-entry inventory](3626-assembly-ef2126c6.tsv) freezes the 541 assembly rows before further C work. All 322,416 bytes matched the US extracted reference. Each row resolved to one source through the owner's GLOBAL_ASM declarations or direct assembly file and to a symbol at its listed address in the correct executable ELF section. The byte comparison covers the full progress extent including alignment. SHA-256 values cover those linked bytes. Subsequent conversions should leave this snapshot intact.

## Conversion triage

| Section | Rows | Decision and evidence |
| --- | ---: | --- |
| Game | 369 | Frame candidates have a negative SP adjustment, saved RA and return. Inspect compiler provenance, ABI and data ownership before conversion. |
| Game | 52 | Leaf review found a return and no JAL or JALR. Check live-in registers and shared exits. |
| Game | 22 | Review register conventions in math, matrix and context owners. |
| Game | 21 | Disassembler handwritten markers warrant review. A marker alone cannot establish authorship. |
| Game | 8 | Shared control includes the sine fall-through, epilogue, trampoline, stack switch and nonstandard return or argument handling. |
| Game | 15 | Eight external entry edges, six without ordinary returns and one unusual call frame require ABI review. |
| Game | 2 | Mixed code and data require separate boundary analysis. |
| Game | 4 | Keep the syscall and three documented handwritten routines in game_DAE50.c. |
| Init | 30 | Keep boot, SDK, hardware and register-specific assembly per the retained Init test and Note 976. |
| Init | 17 | Investigate the bitmap, three-store MMIO, ten decoder entries and five shared diagnostics separately. |
| Debugger | 1 | Retain the 40-word handwritten func_16003650 per Note 013. |

The Game screen applies special-case ownership and source markers before ordinary frame and leaf tests. Literal JAL and branch/J counts scan aligned words of retail Init, Game and Debugger text. Counts describe possible sites, including internal branches. Embedded data can resemble instructions and computed calls are outside this screen. A candidate still needs caller, compiler, object, native and linked checks.

## Boundaries and first candidates

- D_150A9C40 includes table words and the interior func_150AA470 label in D70F0.s. The latter resolves as absolute. In D7980.s, func_150AA814 is a dlabel reached by JAL and includes trailing format strings. Preserve both ranges pending a split audit.
- func_150AD780 falls through into func_150AD78C. func_150A6354 is an epilogue and func_150AD770 issues a syscall. See Notes 014 and 020.
- Start with func_151C05A4, func_151C05F0 and func_151C0644 in generated_1ED0F0. All have callers and ordinary frames. The smaller func_151EF610 and func_1505EEB0 already have documented global address reuse differences.

## Image baseline

The production ELF SHA-256 was e494d039adb5c340fe2fcc30d4fc4c9b897f39b59328602ab897bc8b105c4b63. A fresh default objcopy produced 2,467,612 bytes. The first 2,467,288 bytes match conker/conker.us.bin exactly (SHA-1 842e3d348e3c8ae0039e2ab367ad492f9b5266d8). The remaining eight alignment bytes and 316 bytes of .game_overflow come after the reference. The map attributes the section to game_981E0, game_D5030 and game_14FF90. Removing that section in a diagnostic export reproduced the extracted image. No build rule changed.

The full 67,108,864-byte US cartridge reference has SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The root Makefile uses extracted assets including compressed Game content. A complete reproduction claim requires proving that the rebuilt code feeds the cartridge, accounting for overflow and checking the entire output independently.
