# Debugger register pages

## Debugger

`func_16000590` (`drawFloatingPointRegisters`) now needs 18 of the 53 guards described in [Note 7](007-debugger-context-display-byte-match-20260925.md). The first 48 words and the complete epilogue come from C. IDO retains the context pointer in s5 and produces the retail 48-byte frame without a volatile pointer. The first loop decodes FPCSR cause bits 12 through 17. The second walks 16 saved 64-bit register slots and passes the low word at +4 to the formatter.

The remaining differences lie between +0xC0 and +0x110. IDO loads the bound 16 into s5 and uses BNE. Retail uses SLTI and BNEZ. Four relocation sites move within the second loop setup and body. Each remaining guard checks the new compiler word and bindings. Both versions occupy 79 words with 14 relocations. No compiler-only credit was added.

## Verification

- Run `python3 -B scripts/verify-debugger-register-pages.py`. It recompiles the owner, verifies all guard preimages and replacements against the raw and fitted slots, binds the raw relocations and compares the linked Debugger section with the ROM.
- The actual dispatcher at 0x16000314 selected both pages for all 64 exception masks. Each of the raw and linked bodies passed 128 cases with modeled text and number draws. Checks include event order, register values and indices, row coordinates, unchanged context, stack and saved registers.
- SDK32 at -O0 and -O2 passed the same 128 combinations per profile. Selecting the high word failed both negative controls. The tests do not exercise the live crash display.
- All 22 other compact functions retained their instructions and relative relocations. Production Make preserved 1,475 object hashes, ELF, map, binary and progress. Existing recipe and pointer-type warnings remain.
- All 5,919 linked C functions match without drift. The inventory retains 132 assembly slots. The independently verified US ROM is 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,257 guarded functions now use 92,569 rows. Game has 1,191 guarded functions, Init has 60 and Debugger has six.
