# Note 3439 - Scene initialization

## Main loop and scene state

The main loop func_15007830 calls func_15007B3C at ROM 0x34E70 and does not consume a result. The recovered void routine in game_34F20.c replaces the zero-return placeholder at ROM 0x34FEC through 0x35693. It initializes the requested scene and retains the outgoing scene. The existing shared declaration of D_800BE9F4 is a pointer. This routine uses its 32-bit value as a scene number, so the casts assume the N64 ABI.

The 45 destinations for scenes 19 through 63 match the table at ROM 0x23A510. The owner now binds it to jtbl_80095A50_game. Scene 19 can suppress the signed adjustment from D_800B0DF0. Scene 29 triggers func_151E81EC. Only the selection store depends on func_1509C2A4. The subsequent byte at D_800D2E43 is always set. The final actor scan ends at D_800D121C after 25 slots of 812 bytes each, skipping inactive actors and those with byte 0x127 equal to 255.

## Match and verification

The original 56-byte frame and 426-word length match. 374 words match directly. The other 52 checked adjustments cover temporary register allocation, two independent instruction pairs, the actor cursor spill and reload, and copying a live one instead of rematerializing it at word 355. All five neighboring functions retained their bytes and relocations.

Retail, raw and guarded MIPS agreed across 1,024 simulated cases covering 87 distinct helpers at 90 call sites. The native fixture harness used modeled guest addresses and replayed the same cases at GCC -O0, -O2 and -O2 with UBSan. Tools commit 580407b5 checks 132 combinations of scene and selection state. All 53 regression tests passed. Helper behavior was simulated. Live scene loading, rendering, sound and hardware were not tested.

The independent image comparison accounted for 11 reordered symbol records in five groups. Predicted, isolated Make and production ELF SHA-256 is `c32ecf730c4e3150e9bfdc86665f562f1c08f33850b2552ac3023e7276331324`. The comparison preserved 5,925 other named functions, the other 1,454 objects and 189,088 protected bytes.

Total 5,391 / 5,513 (97.79%). Game 4,718 / 4,840 (97.48%). All 122 remaining differences are in Game.
