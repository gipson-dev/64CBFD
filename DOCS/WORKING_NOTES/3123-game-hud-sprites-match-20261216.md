# 3123 - HUD sprite renderer (2026-12-16)

[game_BC510.c](../../conker/src/game_BC510.c) now implements `func_15090630` in C. The production ELF matches all **195 words** in the slot from `0x15090630` up to `0x1509093C`. IDO emits 178 directly. The remaining 17 positions use guarded adjustments.

## Two passes through the HUD records

The exact dispatcher `func_1508FD38` calls this function at `0x15090078`, passing the cursor returned by `func_15094F40`. It forwards the result to `func_15096934`. The local declaration now uses `Gfx *` for the input and return value. The dispatcher still matches all 238 words.

The renderer always emits the pipe synchronization, combine and other-mode commands. Both passes visit six 16-byte records in ascending order. The address `D_800D24C0` marks the end of the table at `D_800D2460`. This boundary relies on the N64 linker layout. The native harness models it as one past the six-element array.

1. Kinds 1 and 2 share a setup. The first active record triggers a preload of resource `0x4B5` from `D_80091840` before the renderer binds `D_800903D4` (resource `0x4B2`). For each active record, the phase byte goes to `func_15048A40`. The result increases one dimension and decreases the other by up to one fifth of the base size for a unit-amplitude input.
2. Kind 3 uses the same size on both axes. Each of two independent random draws sets one flip bit when its low byte is below 128. The first active record binds `D_80091840`. After each draw, the renderer subtracts `D_800BE9E4` from the signed timer and clamps negative results to zero.

The packet and source layouts follow [generated_C1D70.c](../../conker/src/game/generated_C1D70.c). The record field names describe observed use. The artwork and gameplay meaning of each kind remain unidentified.

## Evidence

- The raw compiler body has 195 words, a 184-byte frame and 26 relocation sites. The packet is at stack offset `0xA4` and the loader output at `0x84`. No instructions were inserted or removed.
- Six guards schedule independent loads, including both high relocations for the floating-point constants. Two restore multiply operand order. One replaces a redundant mask with a move. The input to the OR is either zero or one, so the value after setting bit 1 is always 2 or 3. Eight more guards change temporary registers. In total, 10 rows carry relocation checks. The previous 57,704 rows remain intact.
- The raw and retail instruction sequences each passed 324 cases with full instruction coverage. The [sprite tests](../../tools/tests/test_game_hud_sprites.py) also compare native 32-bit C at `-O0` and `-O2` against the retail trace. They check command words, both texture setups, packet dimensions, signed coordinates, cursor flow, all four flip combinations and timer updates. Negative checks caught 24 source mutations and 85 guard changes.
- Independent assembly and GNU links agreed at five placements. The other 17 functions in the owner kept their bytes, including both assembly routines. All other 1,454 linked objects matched the baseline. The private and production builds matched the full expected ELF. Its 628 changed bytes comprise 611 bytes of code and 17 bytes of symbol and string metadata. The predictor excluded no ranges.
- Both isolated and installed runs passed 216 tests. The shared checks verified 11,391 unchanged helper and fixture files. The dispatcher test double uses the corrected cursor type. The isolated model test declares the loader explicitly after its declaration moved up in the source.
- The test harness controls helper results. It does not verify gameplay or visuals. All seven sampled functions in the port's generated drawroot file were empty stubs. The running port's source provenance remains unverified. No host files, Release artifacts or saves changed.

Production ELF SHA-256 is `7518f9f83beedec20bca32de84e9f5a15b879ce2b6af65a3d42a5b0a26f996c7`. Private archive SHA-256 is `5440c6a9ac1820219e0229a268d184a5578a38c26737eb4f6f20157eeccc36ae`.

## Progress and next function

The fresh production recount gives **5,087 / 5,527 (92.04%)** total and **4,414 / 4,854 (90.94%)** Game. Init and Debugger remain complete. There are 440 differences and zero address drifts. Another 164 matches reach 5,251.

Next, examine `func_1508F9F4` in the same file. Its caller `func_1508F0A4` is exact at the call site `0x1508F0B4`. The 209-word target still has 199 differences. The updater reads the same six records. A controlled execution of its retail instructions found an incoming stack dependency.

- At `0x1508FAA8`, a nonzero duration branches past both stores that clear `sp + 0x44`. The empty-slot check at `0x1508FB30` then reads that word, 12 bytes below the incoming stack pointer.
- With six empty records, the global cooldown at zero, a delta of 1 and an enabled value of 91, an incoming zero left all slots empty. An incoming 1 or `0xFFFFFFFF` created a kind-1 record with timer 54. The private probe covered eight input values and three incoming words. It controlled the random and phase helpers.
- The caller invokes `func_1508F0D4` immediately beforehand. Its 0x48-byte frame places the same word at offset 0x3C. There is no direct stack store there in that routine. The outer call at `0x1501944C` follows `func_1517ABB0`, which saves `s1` at `0x1517ABD4`. Relative to the outer stack pointer, `-0x40 + 0x1C` and `-0x18 - 0x50 + 0x44` both give -36. Trace the saved value and check for indirect writes before choosing a C representation. The observed effect does not establish which values occur during play. Avoid assigning a default to this word without evidence.

No matching credit was assigned to this screen.
