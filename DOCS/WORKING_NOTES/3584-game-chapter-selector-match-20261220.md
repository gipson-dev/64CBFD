# Chapter selector match

## Behavior and state

The only aligned direct call is in `func_151DE8F0` at 0x151DF068. Page 2 calls the handler without arguments and ignores its result. It probes the next available chapter, redraws the old one during fade-out, filters unlocked scenes, scrolls the visible list and schedules `func_151E30C4` on confirmation. The saved scene index can differ from the visible row.

The four persistent bytes are local statics in the order scroll offset, previous row, chapter step and pulse phase. Their initial values are 0, -1, 1 and 0. The test checks the entire 16-byte IDO data section against ROM offset 0x2349E4. The padder binds 44 high and low relocations to D_8008FF24, retaining offsets 0, 4, 8 and 12. This preserves the existing data owner.

## Matching

Compared with [Note 3583](3583-game-chapter-selector-candidate-20261220.md), block scope restored signed scroll updates. Separate RGB temporaries, restoring the old chapter only on a change, and the bottom edge fade expression recovered the instruction count and schedule. IDO emits 625 words with a 192-byte frame. After binding, 597 words match directly. The remaining 28 use one s4/s5 exchange between the prologue and epilogue. No instruction insertion, deletion or branch change is needed.

Tools commit `9478823d` independently derives all 72 ledger entries from the compact object. Run `python3 -B -m unittest tools.tests.test_game_chapter_151df574` in the built US checkout with Unicorn and 32-bit GCC. The test compares 1,024 inputs across retail MIPS, raw bound IDO and native C at -O0 and -O2 with undefined behavior traps. The native harness exposes the four static variables for seeding and readback. Removing the scene write changes the first replay. Resource and display helpers are simulated. No gameplay or screen output was tested.

## Production

The padded object and ELF match all 2,500 retail bytes at ROM 0x20CA24, SHA-256 `75b6dc27cbe4dd92c7f3c366967714b9bd033c84feba4fe4684c36709206f068`. All 59 neighbors remained unchanged. The independent prediction, isolated Make and production ELF agree at `becdf0491bfa8f06891b4189938785a9fd614e040d84cb1c0220566b0a45ef0c`. The checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. No symbol positions moved. Production reports 5,469 / 5,510 exact with zero drift and 41 Game differences.
