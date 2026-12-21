# Viewport mask and sight

## Caller and behavior

The only aligned direct call is at ROM 0x470FC in `func_15019BB8`. The updated declaration takes and returns a Gfx pointer. Rebuilding the caller left its object identical. The renderer clamps scripted percentages, offsets the opening, clips four outside bands and optionally draws a two-pass sight. Mode 1 adds eight brackets. Mode 2 cycles three frames and draws two reflected layers with swapped 28 and 32 pixel gaps.

## Matching

IDO emits 989 words with a 312-byte frame. The 145 expected-word entries account for the 304-byte retail frame, local slots, endpoint registers, instruction order and two added delay instructions. The schedule test derives the changes from raw instructions and relocations. Restoring 0.01f and -399.0f realigns the constant pool at 0x800A7280 and removes six obsolete literal bindings from `func_151814FC`.

## Checks

Run `python3 -m unittest tools.tests.test_game_mask_15180580 tools.tests.test_game_overlay_1517fb9c` from the built US checkout with Unicorn and 32-bit GCC. All 512 mask cases agree across retail MIPS, unpatched IDO and native C at -O0 and -O2. The tests compare the cursor, packets, offsets and animation state with both rectangle helpers active and deterministic texture lookup. An early animation reset fails comparison. The corner helper passed 1,024 cases and the neighboring updater passed 1,500 guest comparisons. No frame was visually tested.

The padded object and production ELF match all 3,964 bytes at ROM 0x1ADA30, SHA-256 `32b479c3a6d22aed328888a1e78b14b783b58cd4fff7004759143b0f98f3d8f5`. Independent prediction, isolated Make and production agree at ELF SHA-256 `be0076f8c66f1ccb3f0c63cf69a7da5b0d34e3fa674b1405cca41abc5cf8436f`. All 27 neighbors, 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. The production recount reports 5,471 / 5,510 exact and zero address drift.
