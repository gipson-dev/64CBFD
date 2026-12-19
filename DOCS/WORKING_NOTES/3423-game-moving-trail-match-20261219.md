# Note 3423 - Moving trail

## Behavior and reachability

ROM 0x22E3BC contains a pointer to func_150F78B4. No aligned direct J or JAL was found. The indirect caller remains unidentified. The routine accepts an actor pointer and returns a signed active flag.

Motion uses the smaller of remaining time and the global time step. Contact can end the effect before expiry and skips the timer decrement. Both paths still advance the position and emit trail samples while accumulated distance exceeds 70 units. Failed child allocations still consume the sample. Successful allocations receive the 44-byte payload.

## Byte comparison

All 347 words at ROM 0x124D64 through 0x1252CF match directly, including the 440-byte frame. Ten relocation entries bind five verified floating-point literals to D_800A1BC4 through D_800A1BD4. No scheduling or register adjustments were needed. The body follows the existing trail routine to reuse its types and preserve existing literal offsets. Neighbor text and relocations are unchanged.

Tools commit `43178a19` checks 768 cases covering trace flags, contact, time, distance, sound and allocation. MIPS and 32-bit GCC at -O0 and -O2 passed with mocked helpers. All 37 linked regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `24ebdee7e0a7bbfb18481fde3891e8096763094497fec33f500280586f950aa6`. The prediction covers two symbol table exchanges involving func_1515F2B8 and func_1518E4A0, and func_150A50C0 and .L1518D65C_game_data. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,375 / 5,513 (97.50%). Game 4,702 / 4,840 (97.15%). All 138 remaining differences are in Game with zero address drift.
