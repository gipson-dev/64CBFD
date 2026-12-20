# Note 3442 - Tinted surface flash

## Behavior and caller

The callback pointer at ROM 0x22EBCC appears beside func_151AF6D4. The two callbacks use the same 36-byte height result, four color records and 88-byte flash structure. The alternate CBFD-Recompiled game_F8590.c helped identify the flow but treated neighboring stack fields as independent locals. Retail reads the facing as an unsigned halfword at actor offset 0x7A and uses a full word for the side comparison. The height helper takes its low byte. The third argument is saved and unused.

If the actor has no transform or the probe misses, the callback exits. Otherwise it samples the tint, sets up the side-dependent flash and submits it with the surface vertices. On successful allocation it copies eight motion bytes to offset 0x128 and releases the object if queue submission fails. Both particle emissions still run after allocation failure.

## Match and checks

The 304-byte frame and 369 of 374 words match directly in generated_F8590.c. Five expected-word guards permute the same five instructions at indices 155 through 159. The floating-point control restore, blue component mask and store, side load and constant load use independent destinations. The full slot at ROM 0xF86A4 through 0xF8C7B matches. All nine neighboring functions kept their code and relocations.

Retail, raw and guarded MIPS agreed on helper traces, packet data and copied motion across 1,024 cases. The 32-bit GCC harness at -O0 and -O2 checked 1,024 cases each. Tools commit 5c025e27 covers both sides, the early returns, allocation failure, queue failure and success. All 56 tests passed. Helpers were simulated. Rendering and live gameplay remain untested.

The independent comparison accounted for seven reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `ae3b953fe27fe42e3bec720be11302c5db94765e105a20e6d91386c3520ba890`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,394 / 5,513 (97.84%). Game 4,721 / 4,840 (97.54%). All 119 remaining differences are in Game.
