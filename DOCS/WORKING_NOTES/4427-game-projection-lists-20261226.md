# Filtered projection display lists

[The original recovery](2601-game-projection-filtered-draw-guarded-byte-match-20261120.md) used 29 guard rows including a shift-mask omission. drawFilteredProjectionLists (func_15035D6C) now emits the retail length of 159 words with 18 relocations. IDO uses the low five bits of the list index through SLLV. Portable builds explicitly mask the index so counts up to 255 remain defined.

The ten remaining rows reflect one saved-register rotation. Red moves from s0 to s1, green from s1 to s2 and the opaque segment address from s2 to s0. The prologue saves the same register set. The independent field checks in the verifier reproduce the entire padded slot from these differences. There are no inserted or omitted words. This remains a guarded function.

## Verification

Run `python3 -B scripts/verify-projection-lists.py` under WSL. The [verifier](../../scripts/verify-projection-lists.py) checks the current compiler output, relocations, linked slot, retail bytes and call from the scene renderer at 0x150318B4.

- Raw and retail MIPS execution agreed across 592 cases, including 72 alias cases and 47,074 ordered public stores. Both streams visited 154 words. The five opaque-path words cannot execute because the product of two bytes shifted right eight is at most 254.
- The SDK32 harness uses the current 92-byte descriptor with the field offsets from its historical 40-byte prefix. It checks 520 cases at each of -O0, -O2 and -O3. The shift-mask, render-mode and culling mutations were detected.
- The private 10-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,992 guard rows cover 1,073 Game, 57 Init and one Debugger function.
