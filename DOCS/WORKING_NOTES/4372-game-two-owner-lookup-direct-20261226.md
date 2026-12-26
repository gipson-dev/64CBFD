# Two-owner linked-list lookup directly from C

[Note 484](484-game-two-owner-linked-list-lookup-match-20260929.md) describes the original guarded version of func_15155FD4. Its native alias is findOwnerNodeByKey. The function returns the first node whose byte key matches the full signed argument, or zero after exhausting both lists. Owner zero takes priority on duplicate keys.

Indexing the two 0x1A0-byte owners eliminates the separate end-symbol declaration. IDO derives 0x800DD190 as 0x800DCE50 plus 0x340. The existing RETAIL_ORDERED_FUNCTIONS Makefile option preserves the four compiler relocation sites in byte order 0, 12, 4, 8 so that each upper half stays paired with its own addend. The result matches all 21 linked words without the eight guards.

Run `python3 -B scripts/verify-game-two-owner-lookup.py` under WSL with Unicorn. The 200 guest cases start at the four retail JAL sites (0x1514D1B8, 0x15155810, 0x15155F48 and 0x15155F9C) using KSEG0 aliases. They exercise the argument delay slots and the lookup through return, with the caller inputs prepared in advance. The native 32-bit UBSan suite tested all 256 subsets of eight nodes and keys -1 through 256, totaling 66,048 cases per profile at -O0, -O2 and -O3. Full caller execution and live gameplay were outside this check.

All eight neighboring functions kept their bytes and relocations. A private full link matched the production ELF byte for byte. The rebuilt object matched the independently padded object and the other 1,474 objects retained their hashes. The ELF, map, binary and progress CSV remained identical. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,904 guard rows remain across 1,171 functions, including 1,113 Game, 57 Init and one Debugger function.
