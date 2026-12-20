# Note 3444 - Ground tiles

## Behavior and caller

The sole direct caller func_15070014 passes D_800D154C as a struct127 pointer. Its object remains identical. A null actor returns immediately. A missed surface probe places the ring at the fallback height. On success, the callback also places tiles 81 through 84 around the contact point using the actor heading and a randomized distance. The original code range check and random draw order are preserved.

## Match and validation

The full generated_F5800.c build emits 484 of 504 words directly with a 360-byte frame. Twenty expected-word guards reorder the ring position copy and fade calculations, including the paired D_800A05A4 and D_800A05A8 relocations. The final 2,016 bytes match ROM 0xF7600 through 0xF7DDF. The other 18 functions retained their code and relocations.

Retail, raw and guarded MIPS agreed in 1,024 cases with simulated helpers and both code check outcomes. A 32-bit native harness ran 1,024 cases each at -O0 and -O2. Tools commit 02c8af18 checks the linked caller, fallback height and all four tile positions. All 58 tests passed. Rendering and gameplay remain untested.

The independent comparison accounted for eleven reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `3377f308eb08d2b6ca9b3de1e76c9a5a5394282985001c2ae8e8abda9dac918a`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,396 / 5,513 (97.88%). Game 4,723 / 4,840 (97.58%). All 117 remaining differences are in Game.
