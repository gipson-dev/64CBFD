# 3618. Actor script queries, 2026-12-21

`func_1509BE40` in `game_C8950.c` saves the argument count, fills `D_800D2F60` and calls `D_80088498[type]` with a selector, command and pointer to the argument words. Entry 1 at ROM offset `0x22CF5C` points to `func_15099C14`. The reconstructed C keeps that three-argument ABI.

The dispatcher handles identity lookup before resolving the actor. Commands 0xB0 and 0xB1 accept missing actors. The remaining handlers read state, project positions, query paths and dispatch interaction helpers. Commands 0xB6, 0xD1 and 0xD2 consume flags. Command 0xE6 clears a pending link even on a failed ID comparison. For 0xC8 a failed first endpoint lookup skips the second endpoint.

## Evidence

- The US slot at `0xC70C4` contains 1,569 instructions and two final alignment words. The compact IDO output has a 480-byte frame, the same 39 call positions and 1,489 matching instructions before guards.
- Both switch tables were checked against the ROM and linked ELF. The compact table contains 99 outer entries and 63 nested entries with text relocations. Every target offset agrees. Make binds the compact read-only references to `jtbl_8009E1B4_game`, with the second table at +0x18C. The original table data stays in place.
- Tools commit `28fdf8ac` provides a pinned scheduling derivation and guest and native checks. Three obsolete placeholder argument stores were removed from the ledger. The 80 new checks cover register allocation, stack locations, call argument order and an early return that loads the saved return address in the delay slot. No words were inserted or omitted. The other three functions in the object retained their bytes and relocations.
- The raw MIPS candidate passed 1,976 comparisons including the full nested selector byte range and absent actors. All 39 call sites ran. The fixture compares selected helper arguments, results, actor and global writes, stack restoration and saved s0. A 32-bit native replay at -O0 and -O2 passed the same cases under UBSan. Helpers were controlled. These tests do not establish live gameplay or behavior for malformed scripts. The 0xCF goal list assumes valid script counts as in retail.
- The predicted image, isolated Make and production ELF agree on SHA-256 `33e3e9dc68bb7f9344d13129dfe58f5fb80604b893e827f40393a52e541e82fa`. The audit accounted for six symbol-table permutations, checked 1,455 objects, preserved 5,914 other function payloads and addresses, and found zero differences in 189,088 protected bytes across 720 owners.
- The recount gives 5,503 / 5,510 overall and 4,830 / 4,837 in Game. The seven remaining differences are all in Game. The shortest is `func_15056B08` at 1,605 words. This change is confined to the decomp and its tools.
