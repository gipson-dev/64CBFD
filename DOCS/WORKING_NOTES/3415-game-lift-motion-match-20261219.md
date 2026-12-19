# Note 3415 - Lift motion

## Behavior and reachability

The retail image has an aligned pointer to func_150BF21C at ROM offset 0x22D7BC. No aligned direct jump or JAL was found. The function takes a record in a0 and has no consistent return value. The lift name describes its motion. The specific in-game object and active caller remain unconfirmed.

The callback can snap to the target before the mode check. A skipped update still transforms the vertices with zero vertical translation. Otherwise it accelerates asymmetrically toward the target and updates sound and state flags. At rest it advances the phase and applies height-dependent sway. It composes two transforms and writes only XYZ in the selected vertex buffer.

## Byte comparison

IDO emits all 337 words directly with a 248-byte frame. The height and speed stores belong inside the movement path. The Makefile binds the five literal floats to D_800A0110. No word guards were added. The isolated object retained surrounding text and relocations.

Tools commit `f1da3680` verifies 1,728 cases with controlled sound, trigonometry and matrix helpers. MIPS checks cover the actor bytes, helper arguments and selected output buffer. Freestanding 32-bit GCC passed the same cases at -O0 and -O2 with selected state, sound and vertex assertions. All 29 production regression tests passed. Live gameplay and hardware were not tested.

The predicted, isolated Make and production ELF SHA-256 is `46eb5e0106077845c573662f397a78152391bc0cd292dc31ecd498eea40588ad`. The prediction accounts for three reordered symbols with their string offsets. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,367 / 5,513 (97.35%). Game 4,694 / 4,840 (96.98%). All 146 remaining differences are in Game with zero address drift.
