# Note 3426 - Region emission mode zero

## Behavior and reachability

func_15013C38 passes the region pointer and scaled density to D_80082F28[mode]. Mode 0 at ROM 0x2279E8 selects func_1500C2F0. It returns void.

Each emission samples a point and uses eleven clock and random pairs. The tenth full unsigned product selects one of nine entries in D_800960F0. Models 72, 75, 78, 79, 80 and 81 use a base scale of 0.5. Models 73, 74 and 76 use 1.0. The final sample adds up to 0.25 to both axes.

## Byte comparison

The 280-byte frame matches. The 375 compact words use eleven scheduling and branch adjustments including a delay-slot nop. Fourteen relocation entries bind the seven constants at D_80096120 through D_80096138. The body follows the other recovered modes to keep their literal offsets intact. All 376 words match ROM 0x397A0 through 0x39D7F. Neighbor text and relocations are unchanged.

Tools commit `1ffbb2f4` checks all nine model IDs, both scale ranges, the dispatch table and emitted descriptors. Both unadjusted and adjusted MIPS and native GCC at -O0 and -O2 passed 256 deterministic cases each. All 40 linked regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `b20f90ff906b869b76508ea390e59fdc8ddf4113ededaa5828ea8103c3e3dd73`. The prediction accounts for four symbol swaps and one rotation of four symbols. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,378 / 5,513 (97.55%). Game 4,705 / 4,840 (97.21%). All 135 remaining differences are in Game with zero address drift.
