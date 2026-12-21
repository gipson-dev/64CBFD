# HUD status renderer

## Caller and behavior

`Gfx *func_151E89A0(Gfx *display_list, s32 unused, s32 alpha)` in `generated_215960.c` continues [Note 364](364-game-hud-status-renderer-reconstruction-20260928.md). The sole aligned retail JAL at ROM 0x2185B8 is in `func_151EB06C`. It supplies the display cursor, zero and full opacity.

The renderer rebuilds the active mask, retains the signed selection sentinel and checks the horizontal distance to the 0x49 target for actors of type 0x25. It emits score rows, nearby and selection markers and warning icons through the SDK graphics macros. A shared player bit and signed digit-loop flags restore the early register lifetimes. The score loop subtracts the quotient times the divisor.

Retail rereads D_8008FDC0 after helper calls. Under the synthetic flag changes below, the earlier C diverged in 439 of 2,048 cases after normalizing the three local output pointers. All 439 involved flag changes. This demonstrates a difference in the model. Whether real helpers cause this during gameplay remains unverified.

## Matching evidence

IDO -O2 -g3 now emits 819 words with the original 344-byte frame and all 16 calls at retail offsets. Direct binding matches 560 words, up from 16 in the previous 801-word body. The regression derives 259 expected-word adjustments from the compiler object. They bind the 6,250,000.0f proximity constant to D_800ABAD8, schedule the player scan and digit branch delays, remap temporary registers, fold a resource increment into its relocation and restore the icon coordinate calculations. No words are inserted or removed.

The 3,276-byte slot at ROM 0x215E50 matches SHA-256 `2e44cef9f8cf16824b91b7163013759e1d31419f0d982ac92da48600ac233694`. All 26 neighboring functions stayed identical.

Independent prediction, mirrored Make and production agree at ELF SHA-256 `17e8bc0a7deccbc230bb93893cc97c96120cbfcfca305704810176db3179c68d`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_hud_status_151e89a0` on Linux with a built US checkout, Unicorn, MIPS binutils and 32-bit GCC. Retail and unpatched IDO agreed across 2,048 synthetic cases, 16,482 modeled helper calls and 806 of 819 retail words executed. The test varies player counts, selection, flags, alpha, score digits, threshold distances, texture failures and changes to HUD flags across calls. It compares the full 4 KiB command buffer, returned cursor, HUD state and helper arguments.

Native C matched 4,417,684 bytes across 1,024 cases at each of -O0 and -O2 with undefined behavior traps. Changing the proximity threshold, score spacing or HUD flag test broke parity. Helpers model cursor movement and controlled side effects. Live rendering remains untested.
