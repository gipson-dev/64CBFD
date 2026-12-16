# 3122 - HUD model renderer (2026-12-16)

`func_150911F4` in [game_BC510.c](../../conker/src/game_BC510.c) replaces a zero-return placeholder. The production ELF matches the complete 208-word slot from `0x150911F4` to `0x15091534` exclusive. **194 words come directly from C and 14 use guarded adjustments**.

## Display-list contract

The only direct caller, `func_1508FD38`, passes its cursor at `0x15090068` and forwards the return to `func_15094F40`. The local declaration now returns `Gfx *`. The caller no longer needs a cast and still matches all 238 words.

- A zero alpha at `D_800D24C8 + 0xBA` returns the original cursor. Otherwise the renderer emits 13 commands plus one per nonzero resource ID, up to 17.
- Segment 8 selects `D_80083440` below full opacity and `D_800835C0` at 255. The transform uses the active bank, angles `-1 - angleX` and `-11 + angleY`, uniform scale 4.05 and translation (667, 152, -1668).
- The renderer reads the bank and alpha again after `func_15043D90`. It binds the current matrix and buffer to segments 3 and 1. Four unsigned halfwords at offsets 0xB0 through 0xB6 control segments 6, 7, 10 and 11 in order.
- Each nonzero ID calls `func_1510D0EC(id, &extent, 3, 0)` and passes the returned address through unchanged. The final model list comes from the state after the loads. The state type describes the observed 0xC0-byte layout. Field names are descriptive and the unused fields remain unidentified.

## Match and verification

IDO emitted the entire function with a 168-byte frame and 25 relocation sites across 11 symbols. The first six guards schedule saved registers and the state address. Eight more rotate floating-point registers and reorder independent scale stores. Four rows carry relocation checks. No instruction was inserted or omitted. The prior 57,690 guard rows and both assembly routines in the owner are intact.

- Independent assembly and links at five placements agreed. The other 17 functions in this object and all other 1,454 linked objects retained their bytes.
- The private and installed builds agreed with the independent full-image prediction. All 668 changed bytes are accounted for by 640 code bytes and 28 bytes of symbol and string metadata. No image ranges were excluded.
- The [renderer tests](../../tools/tests/test_game_hud_model.py) cover 256 cases across four alpha values, two banks, 16 masks and callback state changes. They compare command words, boundary sentinels, return cursors and helper arguments. The retail and raw compiler instruction paths visited every word. Native C passed at `-O0` and `-O2`. The private checks detected 24 source mutations and 70 ledger changes.
- The dispatcher test double now returns a pointer. The isolated timer test declares the loader explicitly because the production declaration moved above the renderer. Both focused suites passed 213 tests. Shared checks verified 11,390 unchanged helper and fixture files.
- The tests control the transform and loader callbacks. They do not establish asset availability or visual correctness. Five sampled entries in the host port's generated drawroot file were empty stubs. The running port's source provenance remains unverified. No port files, Release artifacts or saves changed.

Production ELF SHA-256 is `dba31d3be87816496cd90c21f2ab52994529a7b2aa7b60f323d8f6f461719758`. The private evidence archive SHA-256 is `6f27893b234ffae29531c0287151d4600537c249bd025b099fcf94e04b22377c`.

## Progress

The production recount gives **5,086 / 5,527 (92.02%)** total and **4,413 / 4,854 (90.91%)** Game. Init and Debugger remain complete. There are 441 differences and zero address drifts. Another 165 matches reach 5,251.

Next is `func_15090630`, a 195-word slot with 188 differing words. Check the cursor passed by the same dispatcher at `0x15090078` and eight outgoing calls. This screen earns no matching credit.
