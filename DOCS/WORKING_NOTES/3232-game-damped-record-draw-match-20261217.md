# 3232 - Damped record rendering

Category 6 of `D_8008B4A8` holds the draw pointer at 0x8008B5E8. The linked dispatcher `func_151674F8` calls through offset 8 at 0x151677F8 and 0x151678B0. The signature takes a display-list cursor, an opaque node and a signed 16-bit view. Using the dispatcher's opaque parameter and converting it locally resolved the last eleven register differences.

Negative age leaves the cursor unchanged. An active effect uses the current matrix buffer, scales the three diagonal elements and selects an Euler helper for each record. The fade uses the remaining fraction of the duration. Each record emits two matrix commands, one primitive color, one vertex load and three triangles. The returned cursor advances by 84 commands.

## Verification

- IDO emitted all 181 instructions in a 256-byte frame with 11 relocations and no guards. Five link layouts agreed with separately assembled retail code. All 31 neighbors retained identical code and relocations.
- The dispatcher, six helpers, 52-byte descriptor and four vertices match retail. Across 128 cases, MIPS replay exercised both dispatch windows with the category 6 descriptor, both buffers and both rotation paths. The tests simulate matrix helpers and compare their arguments, output destinations, display-list words and returned cursor. They reached 178 instructions. The skipped words are two division traps and a redundant load bypassed by both rotation branches.
- Native 32-bit C passed at -O0, -O2 and -O3 and detected six mutations. The sibling port contains a generated implementation. No port changes, gameplay or hardware tests were made.
- Private and production Make agreed with the predicted image across 1,455 objects. All 5,947 other function bodies and 189,088 protected bytes stayed unchanged. Production ELF SHA-256 is `f156c15f5dab453985fa3cb4d856351a32f133b5640043ac214fa0cfae53893f`.

The recount gives 5,196 / 5,527 overall (94.01%) and 4,523 / 4,854 Game (93.18%). Another 55 matches reach 5,251.
