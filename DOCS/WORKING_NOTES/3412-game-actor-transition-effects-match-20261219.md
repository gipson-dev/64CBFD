# Note 3412 - Actor transition effects

## Behavior and reachability

An aligned pointer to this callback appears in the retail table at ROM offset 0x22D81C among other actor routines. No aligned direct J or JAL to the function was found. The argument in a0 addresses a record followed by a second record at +0xA0 and an optional third at +0x140 for category 4. The precise caller and in-game actor identity remain unconfirmed.

The routine preserves the upper six flag bits. State 1 resets the linked flags and optional channel. In state 2, a negative delay advances without starting the ramp until the next update. A zero ramp value triggers the selected effect. Mode zero draws three pairs of distinct random indices. It submits three ordinary sounds and four positional sounds. The ramp advances by 30 times the tick step and sends the saturated value to the channel before clearing both counters at state 3.

## Byte comparison

IDO emits 316 words with a 104-byte frame. The retail delay slot computes an adjacent record address where IDO uses a direct field offset. Ten expected-word guards adjust two branch distances, materialize that address, reschedule the true flag, rebase both byte stores and move the callback spill and three reloads from stack offset 64 to 68. The extra instruction shifts later offsets. With the insertion aligned, 307 original words agree. The adjusted 317 words match all 1,268 retail bytes.

Tools commit `88655c54` checks the linked code. Both raw and adjusted MIPS passed 1,920 cases against a separate model with deterministic random inputs and mocked helpers. The guest checks include all 480 record bytes and helper arguments. Native 32-bit GCC at -O0 and -O2 passed the state and call summary checks. All 26 production regression tests passed. No live gameplay or hardware test was performed.

The predicted, isolated Make and production ELF SHA-256 is `4c2f242aa4c9691999b986508b75b809d4c8d806aa9aeb467aa9326d73bdbe2b`. The symbol table retained its order. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,364 / 5,513 (97.30%). Game 4,691 / 4,840 (96.92%). All 149 remaining differences are in Game with zero address drift.
