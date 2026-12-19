# Note 3403 - Type-46 strip renderer

## Callback and geometry

The sole entry pointer at ROM 0x230DA8 is the draw slot at 0x8008C2E8, descriptor 70 in the 0x34-byte table at 0x8008B4A8. The dispatcher `func_151674F8` passes the display-list cursor, node and signed 16-bit view. There are no direct JAL callers. See Note 2204 for the adjacent distance updater.

Inactive records preserve the cursor. The renderer selects a vertex bank and per-view color state. It scales the cross product of the segment and sight vectors to the width at 0x800A0400, or uses a zero offset when their cross product vanishes. It writes four positions and texture coordinates, leaves flags and colors alone and submits two triangles.

## Matching and verification

The production slot at ROM [0xF2B54, 0xF3038) matches all 313 words. IDO emits the 176-byte frame and the full routine. 131 words match directly and 182 expected-word guards normalize register choices, spills, scheduling and operand order. This is a guarded C match.

An independent comparison verified temporary register permutations in setup, the camera pointer spill and the commutative address addition. On each normalization path it checked the branch predicate, floating expression trees, input loads, 26 ordered output writes and final cursor. The length product permits reversed multiplication operands for finite inputs.

Raw and guarded MIPS and native 32-bit GCC at -O0 and -O2 each passed 512 cases against retail with controlled graphics helpers. Tools commit `8c59814c` independently checks the production slot, descriptor, constant, calls, cursor, record and commands against a rounded float model. All 17 regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `a655765813d1c1b4eaf9d3e280f5e7ee62957085fb0e30c16b43096bd0b41fa9`. Six symbol entries changed order. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,355 / 5,513 (97.13%). Game 4,682 / 4,840 (96.74%). All 158 differences remain in Game with zero address drift.
