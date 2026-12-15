# 3095. Channel dispatcher `func_1500BEC0`

2026-12-15 · N457 · Game · `conker/src/game_36680.c`

The dispatcher now matches all **198 instructions** from C, plus two zero alignment words. Its 72-byte frame and 49 relocation sites match. No new word patches, insertions or omissions were needed. The old placeholder differed at 190 of 200 words.

## Startup and data flow

`func_1500E470` calls the dispatcher at `0x1500E56C`. Its declaration in `game_3B920.c` now states the no-argument, no-result interface. The reset runs before the scene-capacity and mode checks. On the active path the dispatcher applies fifteen presets, reloads capacity, allocates 14 bytes per vertex and calls `func_1510F800(0)`.

Bits 16–19 select a one-based channel. Zero skips the descriptor. Bits 20–22 select one of eight rules in the channel's row. Each rule supplies a callback index and signed parameter. The indirect call at `0x1500C074` passes the parameter, selector, zero-based channel, inverted two-bit texture index, vertex cursor and triangle pointer. The six entries at `0x8008CEB8` share a three-pointer triangle layout. Five handlers now use indexed point access, like the projection callback. Their compiled code stayed identical.

Each callback returns the next vertex cursor. The dispatcher increments the channel count, clears byte 11 of each emitted vertex, selects the first sort axis and calls `func_1517B89C(0, count - 1)`. Four timer iterations per channel consume one random byte each and an additional random value when the modulus is nonzero.

## Verification

- Compared the original instructions, primary IDO output, processed object, padded layout and independent reference. At five placements the raw call to `func_1500AD84` tracks its compact address eight bytes earlier. The standard padder restores its retail address. All 15 GNU links passed.
- Private and production Make each compiled two units. All 1,454 other objects, including the startup caller, stayed byte-identical. The full ELF matched the prediction and independent reference with no excluded bytes. Of 641 changed bytes, 601 are code and 40 are symbol and string table metadata. All 189,088 protected bytes matched. The follow-up Make plan had no compiler work.
- The guest runs the original dispatcher instructions with controlled helper returns. The native test compiles the recovered C and all six callback signatures and compares the recorded arguments and timer values. Seven scenarios cover early exits, missing descriptors, nonpositive counts, the unmarked entry and all 40 rules. The expanded channel set exercises both sides of the high channel bit. Both environments passed 105 focused tests and detected 21 deliberate faults each.
- Rechecked 11,364 unchanged helper and fixture fingerprints. Broader historical results were reused. The separate dirty tools checkout stayed intact. Graphify refresh scope covers the edited owners and new test.
- The sampled host output contains empty stubs for all six inspected symbols. Its relationship to the active host build remains unverified. No host files, Release build or saves changed. These checks establish N64 build and fixture behavior only.

## Recount and next step

Total **5,057 / 5,527 (91.50%)**. Game **4,384 / 4,854 (90.32%)**. Init and Debugger remain at 492/492 and 181/181. Zero address drift, 470 still different. Another **194** matches reach 5,251.

Next inspect `func_1517B89C` in `generated_1A89B0.c`. All 196 words currently differ. The original compares signed halfwords at offset 0 or 4 in 14-byte records and makes two recursive calls. Check the other external caller `func_1517BBAC` and the unused result before settling the return type. This screen earns no credit.

Production ELF SHA-256 `d3de502327f9753c94d4b8cb883dbba0923bea22c0a084ed4a26ad50b47533ee`

Private verification archive SHA-256 `607aa90864248cb51e2bb88bb1611e3f8b996d6ad3022005eee0ddc7f097a9d0`
