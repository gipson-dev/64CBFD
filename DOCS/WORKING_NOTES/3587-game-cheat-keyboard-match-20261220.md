# Cheat keyboard match

## Input and feedback

The HUD dispatcher `func_151EC3E8` passes the display-list cursor at ROM 0x219960 and uses the returned cursor. With no key resources the routine returns immediately. Signed byte loads allow a negative column or row to wrap and a released key to rise back to zero. The six rows contain 6, 6, 6, 6, 5 and 1 keys. Row four has delete, period, Y, Z and submit. Row five supplies space.

Submission compares up to 19 characters against 32 columns in the menu string table. It selects the highest surviving bit, handles mutually exclusive bits 10 and 11 and checks complete words on failure. The first repeat of an unrecognized entry selects response 199. Subsequent repeats continue incrementing the counter. The renderer emits 97 commands for the thirty key models and requests text and cursor drawing separately.

## Compiler and tests

The obsolete argument-home omission for the placeholder was removed. IDO emits the original 208-byte frame, all 17 call sites and 642 of 665 words directly after relocation. The 23 guarded differences cover reuse of the menu address in s0, scheduling of branch delay slots and argument loads, and equivalent register copies. The schedule test derives the adjustments from raw IDO output.

Run `python3 -m unittest tools.tests.test_game_keyboard_151ee184` from the built US checkout on Linux with Unicorn and 32-bit GCC. All 512 synthetic cases agree across retail MIPS, unpatched IDO and native C at -O0 and -O2. They exercise every key, absent resources, input limits, repeats, code filtering and actor feedback. The harness checks state, text, display commands and helper events with deterministic service stubs. A changed repeat threshold fails comparison. No live gameplay, audio or rendered frame was tested.

## Image audit

The padded object and ELF match 2,660 bytes at ROM 0x21B634, SHA-256 `e301de4277f149817e6e569a8b205d23ccea8bfb188ba8b17d5b7e9cd36475ea`. All 26 neighboring functions stayed unchanged. Independent prediction, isolated Make and production agree at ELF SHA-256 `7f637139c82fd03c0dd5972d82bd3bb540fabb29d86f0257ba12de580da4e86d`. The audit preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. The recount reports 5,472 / 5,510 exact with zero address drift.
