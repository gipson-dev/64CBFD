# Note 3445 - Segment effects

## Behavior and caller

The two call sites are in func_151C86AC. Event 0x20 supplies the actor after checking eligibility. Event 0x3A with selector 2 supplies NULL. Both paths submit two oriented bursts, two flashes and two surface effects, play sounds 757 and 758 and release the segment. Only the actor path requests the additional cues. The alternate CBFD-Recompiled draft helped identify the flow. Retail uses floating-point direction negation and halfword-aligned rotation copies. Header and Header2 carry the flash and integer position.

## Match and validation

Initializing the state pointer at declaration and passing the random float expressions directly preserves both pointer lifetimes and the 240-byte frame. IDO emits all 396 words directly after relocation. No new word guards. The 1,584 bytes match ROM 0x1F5E4C through 0x1F647B. The other 45 functions in generated_1F4650.c retain their text and relocations.

The MIPS comparison checked 1,024 cases with modeled helpers including random draw order. A 32-bit native harness checked 1,024 cases each at -O0 and -O2 with deterministic random values. C argument evaluation order is compiler dependent. A future host port should explicitly sequence the float draw before the integer draw for each surface effect. Tools commit 97472295 checks both linked event paths and rejection. All 59 tests passed. No gameplay or audio playback verification.

The independent comparison accounted for seven reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `359d3261cc06f406e4c54f1ba0fb7f891ced538fbcb59c5d3a1879f35ebf7808`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,397 / 5,513 (97.90%). Game 4,724 / 4,840 (97.60%). All 116 remaining differences are in Game.
