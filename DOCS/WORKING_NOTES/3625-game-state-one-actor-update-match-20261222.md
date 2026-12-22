# State 1 actor update - 2026-12-22

## Result

`func_1504CB98` in `conker/src/game_77AD0.c` replaces the return-zero stub. The production US ELF matches retail across all 4,500 words at ROM offsets 0x7A048 through 0x7E697. The converted set now matches in full, with 492 Init, 4,837 Game and 181 Debugger functions. Conversion covers 5,510 of 6,051 functions and 85.71% of bytes. The 541 assembly entries include 47 Init, 493 Game and one Debugger function. Review those for handwritten code before selecting further C work.

## Dispatch and behavior

`func_1504A730` passes the actor in a0 via jalr at 0x1504AB2C. The state table entry `D_80086014[1]` is at ROM 0x22AAD8 in `asm/data/22AAC0.rodata.s`. There are no direct callers. The update handles recorded controller input, movement, turning, contacts, impacts, cooldowns, falling and state restoration. It preserves the order of 95 direct calls to 61 targets.

## How the match was obtained

The Makefile compiles the update separately with `-Olimit 5000` to preserve the surrounding owner's code. IDO emits an 18,000-byte body with a 448-byte frame. Before guards, 1,300 of 4,500 linked words matched. The tools commit `0f47c0be` supplies `experiments/game_actor_update_1504cb98_schedule.py` and its JSON plan for the compact object before padding. The plan pairs 4,346 instructions, with 1,333 moves, 3,455 register fields, 94 branch displacements and 154 explicit edits. These categories overlap.

The ledger checks 3,200 changed words and one relocation-only difference. The HI16 at 0x1504F768 changes from D_800CC2D0 to D_800CC26C despite identical linked bytes. The function goes from 535 to 543 relocations. This is a guarded linked match. A compiler-only match remains separate work.

## Verification

- Compared 6,656 guest pairs and 13,312 controlled native cases across 32-bit O0 and O2. All 95 missing-call controls were detected. The store trace agreed on the order of 310,183 observed non-stack stores at 283 sites including delay slots.
- Both schedule parsers reproduced the ledger and rejected malformed inputs. The padder rejected 158 instruction mutations and three relocation mutations. The surrounding 29,152 bytes and 786 relocations stayed unchanged.
- Isolated Make, independent prediction and production agreed. All 1,454 other objects, 5,914 peer functions, 189,088 protected bytes across 720 owners and four conversion CSVs stayed unchanged. The ELF symbol table reordered 183 entries. The follow-up Make check required no rebuild.
- Production ELF SHA-256 `e494d039adb5c340fe2fcc30d4fc4c9b897f39b59328602ab897bc8b105c4b63`. Matched slot SHA-256 `a3f98060c5df7c7dd929d8eebfef78493a1777e0070f58da369b9a7132195e20`.

## Native limits

State 0x1B skips heading initialization in retail. Varying prior stack contents at sp+0x1BC affected 29 of 1,152 traces. Native C initializes the heading to zero. Native C also treats a contact byte of 0x80 as no contact to avoid indexing record -1. The guarded N64 output retains retail behavior. Controlled tests with stubs and selected fields do not establish gameplay parity or whole-ROM identity.
