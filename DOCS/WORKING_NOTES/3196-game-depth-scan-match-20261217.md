# 3196. Bidirectional depth scan, 2026-12-17

`func_1512B1B8` in `conker/src/game/generated_157840.c` now matches the full 225-word slot at ROM 0x158668. Eleven of this file's 15 slots match retail. All 14 neighboring functions stayed unchanged.

## Scan behavior

The routine moves the two search extents five percent toward the selected preset. Retail narrows the horizontal extent before adding half a unit. The two loops start at a quarter of the extent and scan in opposite directions from the supplied column, subject to each side's screen boundary.

Each sample uses its upper three bits to select one of eight shift and bias pairs at `D_80089630`. The scan subtracts the decoded depth from the reference and passes the result to `func_1512B630`. A successful transition stops that direction. The second scan uses the next 12-byte transition record.

## Calling convention and tests

The retail caller `func_1512AD54` passes the actor, column, row and reference depth at 0x1512AF6C. The delay slot loads the column from the caller's stack. The scan does not use the row after saving it. Both outbound calls target the matching transition routine. The caller remains a placeholder.

- IDO produced 225 words and a 2,680-byte frame. Of those words, 177 required no ledger entries. Two entries bind the unchanged smoothing literal to 0x800A3678. The other 46 schedule the same loop operations and adjust branch distances. No instructions were added or removed.
- Five paired links agreed on the padded code and all 18 relocations. The guest harness entered through the retail call and delay slot with modeled transition responses. It checked arguments, stack spills, preserved registers and memory across 256 cases. It reached 221 of 225 instructions. The four skipped instructions handle negative division rounding inside loops that require a positive extent.
- Native tests compared 256 fixtures at each of GCC -O0, -O2 and -O3. Eight guest mutations and five native mutations were detected. The isolated and installed suites each passed 465 tests. The dependency audit checked 11,477 unchanged helpers and fixtures.
- Ordinary Make and the independent whole-image prediction agreed. All 1,454 other objects remained identical. The 746 changed bytes comprised 744 code bytes and 2 symbol-table bytes. The ELF size did not change.

Production ELF SHA-256 was `3cd771d8260d053065e3d28a3e27b7b216cf7e7f4fcc9968772a9d2491e13eb7`. The private archive SHA-256 was `becd815d51ac130e207d8641ad07da806ddefcf3d95765b661000d16998a60ce`.

The sampled PC-port generated source contains an empty scan routine. Its relationship to the active host build remains unverified. No host files, saves or Release artifacts were changed. The tests do not establish full caller execution or visual gameplay behavior.

## Recount and next work

Total 5,160 / 5,527 (93.36%). Game 4,487 / 4,854 (92.44%). Init 492 / 492 and Debugger 181 / 181. Zero drift. Another 91 matches reach 5,251.

Recover `func_1512B730` next. It is the last unmatched direct helper in the retail body of `func_1512AD54`. The collision query `func_150AC9C0` also remains open.
