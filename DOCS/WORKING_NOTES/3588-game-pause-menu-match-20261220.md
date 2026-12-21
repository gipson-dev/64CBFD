# Pause menu callback match

## Dispatch and behavior

`func_151E51EC` calls the active mode through `D_8008FDEC[D_800E0B94]` at 0x151E52AC. The first table entry at ROM 0x2348AC points to `void func_151DDC20(void)`. The address taken by `func_151E7EF8` is the beginning of the checksum range described in Note 356. The sum up to 0x151DE7D4 remains 0xBFC924E3.

The callback polls for Start, selects the first eligible port, updates time and handles two or three menu options and their confirmation states. Retail seeds the horizontal latch from the vertical stick value when opening the menu. Subsequent frames compare horizontal and vertical motion to the previous readings. The confirmation path retains the aligned cartridge transfer and conditional fallback request.

## Compiler layout

IDO emits a 152-byte frame and 681 words. Retail loads the previous stick address again at individual uses. IDO keeps it in t4 and reuses the loaded byte. The schedule test derives 258 expected-word rows from the raw instructions and relocations, including seven omissions and eleven insertions. The changes restore the address loads, temporary registers and branch scheduling. Two inserted words preserve the unreachable second return at 0x151DE6CC inside the existing slot.

## Verification

Run `python3 -m unittest tools.tests.test_game_pause_151ddc20` on Linux with the built US checkout, 32-bit GCC and Unicorn. All 1,024 synthetic cases agree across retail MIPS, unadjusted IDO and native C at -O0 and -O2. The test compares state, text requests, sounds and simulated service events. It exercises both cartridge-check outcomes and records the fallback destination without writing there. A changed stick threshold fails comparison. No hardware, visual or live gameplay test was performed.

The padded object and ELF match 2,740 bytes at ROM 0x20B0D0, SHA-256 `2eaa696af6725c9fdbc4fecf77d7929da725b9b3eb8b0ccdb4abe7b9aa46bb83`. All 59 neighboring functions stayed unchanged. Independent prediction, isolated Make and production agree at ELF SHA-256 `1b297bcbe6d8cf5890db82251f11068647ff7567074ec2d4ee22ffb2c50b17d8`. The prediction accounted for 14 symbol-table permutations. The audit preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports 5,473 / 5,510 exact with zero address drift.
