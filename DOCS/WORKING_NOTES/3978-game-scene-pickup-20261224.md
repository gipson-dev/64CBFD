# Scene pickup update - 2026-12-24

Converted `func_1511DF6C` in `conker/src/game/generated_142560.c`. The only aligned Game data reference is the update field of D_80088C90[40] at 0x80088E70. The loader func_150039E0 copies this pointer to the scene record at +0x38. The dispatcher func_15113E54 checks the status and inactive bytes before passing the record to the callback.

## Behavior

The first update allocates 16 bytes of state, saves the target size and clears all three scales. The pickup grows, pulses, holds at full size, then shrinks on collection. Models 0x59 and 0x5A skip the spin and lift updates. Model 0x54 adds an exclusion check and a scene 0x2D gate.

The first eligible actor within the strict horizontal and vertical limits supplies its unique ID. Mode 1 requires a zero actor flag byte at +0x128, mode 2 requires a nonzero byte, and mode 3 requires a clear low bit. Collection runs the sound selector and scene helper before the first shrink step.

## Verification

- `python3 scripts/verify-1511df6c-pickup.py` compared the unpatched IDO output with retail in 2,112 cases. The harness runs the original cosine routine and tests direct calls plus the scene dispatcher. It models allocation, zeroing, lookups, actor dimensions, sound and scene effects. Calls and complete record and state bytes matched, including 143 direct and 139 dispatched collections. The last 64 cases independently check actor filters and exact distance boundaries.
- Private 32-bit native builds at -O0 and -O2 matched selected outputs, state and helper calls in 1,024 direct cases per build with cosine fixed at 0.5 on both sides. Changing the phase increment or mode 3 filter failed comparison at both levels.
- IDO emits the full 517 words, a 120-byte frame and 60 matching relocations. The 74 guards change only floating-point register fields, including two commutative cosine multiply operand swaps. No words were inserted or removed. The padded object matches retail.
- Production Make rebuilt one owner. All 1,475 objects, ELF, map, binary and 189,088 protected bytes stayed identical. All 5,908 converted functions match after linking. The guard table has 96,050 rows and 4,111 functions remain guard-free.
- The 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The inventory verified all 541 original slots. There are 143 assembly routines totaling 93,780 bytes and seven frames for further review.

Next inspect func_150D5A6C, which has three direct calls in two C functions and no aligned Game data references to its interior. The smaller func_151D3480 has six interior references to resolve. No host-port source change or visual gameplay claim.
