# Game controller polling

[pollControllerInputs](../../conker/src/game/generated_48FD0.c#L35) (func_1501BBB8) emits 265 of 278 words directly. The signed player count comes from D_8008FD90 or the four-player override. Each history loop now takes an unsigned 16-bit button snapshot separate from the slot index. The explicit promotion on history writes preserves the unsigned loads and all 16 bits.

This removes 50 modifying rows. The 13 remaining changes only remap t3 to a1 for the two loop bounds and a1 to v1 for the button snapshots. Every remaining offset was guarded previously. All 60 relocation sites and the 96-byte frame are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-controller-poll.py` in WSL. The [verifier](../../scripts/verify-controller-poll.py) compares the compiler and fitted words and relocations, checks the linked slot against retail and verifies both calls in game_45B80.c at ROM offsets 0x45BFC and 0x46530.

Run `python3 -B -m unittest -v tools.tests.test_game_controller_poll_match` with Unicorn installed. The expanded suite passed 512 cases on each of the retail and raw streams. It exercises every signed count byte, mode 29, repeated port mappings, disconnected controllers, pending buttons, axis thresholds and recorded playback. The playback routine runs connected. The message queue, controller read and EEPROM calls are modeled.

A private freestanding 32-bit GCC replay passed the same 512 fixtures each at -O0 and -O2 with undefined behavior traps enabled. Both profiles rejected unsigned counts and loss of button bit 15. No live controller or gameplay test was performed.

Independent fitting reproduced the entire eight-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
