# Multiplayer team setup

## Interface and behavior

`void func_151E1744(void)` replaces a zero-return placeholder in `generated_20AE20.c`. The sole direct call at ROM 0x20C5A4 is in case 1 of the menu dispatcher `func_151DE8F0`. The caller passes no arguments and ignores the return value.

The menu reads a 12-byte rule record, limits team changes by controller count and capacity, and fills vacant positions with CPU slots. Two-team matches support a size offset. The draw pass places the headers and alternates roster entries around each column center. Confirmation selects the next callback. Cancellation starts a fade before the menu changes.

## Matching method

Only this function uses the paired IDO build with loop unrolling disabled. The ordinary object supplies the other 59 functions. The paired compiler emits the 200-byte frame and 720 words with all 22 calls at their retail positions. After resolving the initial four -12 offsets against D_8008FF34, 597 words match directly. The ledger checks 125 entries including the two offset bindings. The regression test derives them from the compiler output by renaming registers, moving independent instructions and scheduling the count pointer increment in a branch delay slot.

## Verification

Run `python3 -m unittest tools.tests.test_game_team_setup_151e1744` on Linux with the built US checkout, Unicorn and 32-bit GCC. The 640 synthetic cases use five retail rule records, one to four controllers, varied inputs, fades and roster sizes. Retail and unadjusted MIPS agree on state and 16,755 simulated helper events. The native C builds at -O0 and -O2 agree on state and normalized events. The replay covers 707 of 720 retail instructions. A deliberately incorrect column center fails seed 0. This suite does not establish live gameplay behavior.

The padded object and linked function match all 2,880 bytes at ROM 0x20EBF4, SHA-256 `c93b8a15c1ffcb7921b4c5c94b499a746765d3abd74c834ccbc7baa9dae88335`. Independent prediction, isolated Make and production agree at ELF SHA-256 `81846147d348b21b0e9590e4cb8f1f5bf286d213bd4114f8720b70940b7c9d38`. All 59 neighbors, 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. Production reports 5,477 / 5,510 exact and zero address drift.
