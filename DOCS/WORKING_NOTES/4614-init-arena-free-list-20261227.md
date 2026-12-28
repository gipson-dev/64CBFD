# Init arena free list direct match - 2026-12-27

The startup routine func_10001194 calls initializeArenaFreeList (func_10003BD0) at 0x1000122C after the RAM limit is selected and before the framebuffers are allocated. The arena starts at 0x800E9D10. Its first block has four null links and a usable size equal to the selected limit minus the base and the 0x14-byte header.

The initial free-list head now takes the value just assigned to the tail, D_800380BC. The cast back to struct54 * agrees with the allocator in init_3C40.c. This lets IDO retain the tail address in a1. The former 27-word body needed a word inserted to complete that address. All 28 words and 12 relocations now match directly. All 20 guards from [Note 491](491-init-arena-anchor-initializer-match-20260929.md) were removed.

## Verification

Run python3 -B scripts/verify-arena-free-list.py under WSL with Unicorn and 32-bit compiler support.

- The fresh IDO object, fitted function, linked ELF and US image agree. The verifier also checks the startup call in the ELF and ROM.
- 64 MIPS runs compared the header, all four anchors and surrounding memory at both RAM limits (0x803F5000 and 0x807F5000). Omitting each anchor store individually failed the comparison.
- Eight native allocator tests passed at each of -O0, -O2 and -O3. These include initial ownership, alignment, exhaustion and mixed-direction allocations. No hardware or gameplay test ran.
- Focused Make retained all 1,475 production object hashes, ELF bytes, 20,292 symbols, map, binary and progress. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The audit retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Progress

Compiler-only matches now total 4,934 of 5,919 (83.36%), including 437 of 492 Init functions (88.82%). The ledger contains 83,560 rows covering 929 Game, 55 Init and one Debugger function.

The Game registry variants did not reduce its 64 guards. The child-chain release variant moved a call relocation and remains private. No Game or Debugger credit changed.
