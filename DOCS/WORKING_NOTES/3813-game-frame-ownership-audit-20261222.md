# Game frame ownership audit - 2026-12-22

Run `python scripts/verify-assembly-inventory.py --callers` from the repository root after building the US ELF and progress CSV. The verifier compares the original [541 slots](3626-assembly-ef2126c6.tsv) with their linked symbols, section addresses, lengths, reference bytes and frozen hashes. It also rejects assembly rows outside the inventory. No private inputs are distributed.

At 5cf904ab all 322,416 bytes passed. The remaining 289 assembly slots cover 241,556 bytes across 241 Game, 47 Init and one Debugger routine. The original 154 remaining Game frame candidates include three special cases.

| Slot | Evidence | Decision |
| --- | --- | --- |
| func_15001A08 | PI access and a second return stub at D_15001B08. The checksum loop in func_150AEB9C uses that address as its exclusive end. | Preserve the boundary and both labels. Review PI behavior and the checksum window together. |
| func_150183D0 | Internal labels at 15018470 and 150184B8. The helper func_15018500 reads the caller's saved a3 at sp+0x44 and returns through s4. | Retain the shared decoder assembly together. The helper was already in the exit-review group. See [Note 2366](2366-game-camera-state-private-screen-20261113.md). |
| func_150A4B04 | The first file contains 252 of 295 words. The 26-word restore path at 150A4EF4 and 17-word path at 150A4F5C share the frame. The jump at 150A4F98 targets the restore path. | Retain the three fragments together. Treating the missing 43 words as padding would lose executable code. |

The source screen checks consecutive address and word annotations against the linked bytes. Five other frames omit only trailing zero words. Two each follow func_150A6860 and func_150A7DF0. One each follows func_150BDB70, func_151C4B0C and func_151D2830.

## Next conversions

Of 151 frames still requiring review, 53 have only C callers among direct Game JAL sites, 48 have at least one assembly caller and 50 have no such site. The scan decodes aligned words inside Game progress extents. It cannot establish indirect calls, jump-table ownership or execution of a given word. Verify each caller before adopting a prototype.

Start with func_15044ED0 in generated_71820.c. Both direct sites at 15045358 and 150467BC belong to converted functions. The owner declares the position pointer, threshold and HeightResult71820 output. Check the existing callers' result semantics and the full 508-byte extent.

## Controls

In-memory changes to an ELF instruction, the final split source fragment and a progress extent each caused verification to fail. The audit changes no production code, guards or matching credit. Whole-ROM verification remains a separate check.
