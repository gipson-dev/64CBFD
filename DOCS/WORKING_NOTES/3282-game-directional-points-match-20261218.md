# 3282 - Directional points

## Behavior

`func_15149264` dispatches `func_150D1C30` through index 46 of `D_8008A4E8`. The pointer at 0x8008A5A0 is stored at ROM offset 0x22F060. The indirect call is at 0x151492B0.

When flag bit zero is clear, the callback hides all attached points. Otherwise it advances three angles using `D_800BE9A4`, builds a rotation matrix and transforms one direction per occupied slot. The table contains six vectors of length ten along the positive and negative Y, X and Z axes. On a hit the callback writes truncated coordinates and scaled intensity. Misses hide the point and preserve its other fields.

## Verification

The 240-byte frame and 207-word length match before adjustments. The 106 guards account for the embedded state base, register allocation, matrix address calculation, scheduling and a shared load in the inactive path. Two guards preserve relocations. All seven relocation sites passed five link layouts. Four neighboring functions stayed unchanged.

The guest comparison covered 132 cases across retail, raw C, the padded object and private Make. It reached 205 instructions. Words 144 and 152 follow unconditional branches and their delay slots and have no incoming branches. The guest modeled the three providers and checked FCSR restoration. Native 32-bit GCC passed 129 defined-range cases at -O0, -O2 and -O3 and detected five mutations. Three out-of-range float conversions were guest-only. The sampling provider `func_150AC9C0` remains unmatched. Visual behavior has not been tested.

Private and production Make agreed with the independent prediction. Two pairs of ELF symbol table entries exchanged order. All 5,947 other named functions retained their addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `90c72f2f2e790a36621a270d11bf7433c2d0eda5937e24a87b6dc483100c2427`.
