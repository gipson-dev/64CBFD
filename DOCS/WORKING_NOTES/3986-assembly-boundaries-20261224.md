# Remaining assembly boundaries - 2026-12-24

At d3018c77 the linked ELF and extracted image agree on all 541 original slots. The 136 assembly slots total 72,668 bytes. Run `python -B scripts/verify-assembly-inventory.py --boundaries` for a live table after the normal inventory checks. Run `python -B scripts/test_assembly_boundaries.py` for synthetic delay, return, branch, trap and call cases.

## How to read the report

The scanner walks from each assembly entry, follows direct local targets and assumes calls can return. It stops at register jumps and traps. It records direct departures other than calls, including continuation after a call, fallthrough and delay words in the next slot. Entry calls are counts of aligned direct call encodings from outside the slot. Other inbound sites include jumps, branches and calls to interior addresses. Aligned scanning can encounter data. Computed targets, indirect callers, alternate entry points and exception resumption require separate review. An ra return alone cannot establish the C calling convention.

19 slots have direct departures. Capstone independently confirmed all 34 reported jump and branch targets against the US bytes. The other departure is the fallthrough from 150AD788 to 150AD78C. The syscall at 150AD770 stops before its alignment words. Init jumps from 100061F0 to 1000777C. In all sections combined, 24 slots have inbound references other than entry calls and 25 have register exits other than ra or traps. These groups overlap.

## Game review decisions

| Entry | Evidence | Decision |
| --- | --- | --- |
| 15018500 | Saves ra in s4 and returns through s4 at 150186C0 | Keep with decoder frame |
| 150A43E0 | Branches to 150A43D8 and 150A3F5C and jumps to 150A3BAC | Keep actor scan together |
| 150A50C0, 150A5378, 150A5708 | Transfers into 150A5174, 150A579C and ten paths in the next slot | Preserve the shared renderer frame per Note 3733 |
| 150AB1F0, 150AC3E4 | First reaches 150AC2D8 and jumps through t1. Second jumps back to 150AB228 | Audit as a group with interior entries |
| 150A4FA0, 150A5AB8 | First jumps into 150A3BAC. Second consumes t0 through t2 and produces t3 | Keep private conventions per Note 3733 |
| 150AC344 | Reads sp+0x150 and t0 on entry and writes f31 in the return delay slot | Preserve caller frame access |
| 150AD364 | Reads f26 and t2 on entry and uses gp as scratch | Preserve the ray query interface per Note 3580 |
| 151F8CF0 | Both callers supply the window pointer at sp+0x10. The callee reads sp+0xA0 after reserving 144 bytes | Retain probable handwritten transform per Note 3466. Authorship remains inferred |

This covers the six exit-review entries, the ABI entry and all five leaf-review entries. None qualifies as a new standalone C match from this evidence. No source ownership, guard rows, ROM inputs or host-port files changed.
