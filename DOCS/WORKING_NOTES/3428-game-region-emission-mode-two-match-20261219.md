# Note 3428 - Region emission mode two

## Behavior and reachability

func_15013C38 passes a region pointer and scaled density to D_80082F28[mode]. Slot 2 at ROM 0x2279F0 selects func_1500CE4C. It returns void.

Each emission uses eleven clock and random pairs. The first ten samples use the low 16 bits of each product. The last uses the unsigned product modulo 156 to select a shade from 100 through 255. The child starts in the middle half of the vertical span. The nearer boundary limits its amplitude. Allocation receives an 88-byte request with 74 initialized bytes. Success copies all 28 bytes of motion data to child offset 0x110.

## Byte comparison

The compact function has 344 words and a 280-byte frame. Its relocated raw form matches 146 word positions. The ledger checks 204 positions, including ten bindings for five floats at D_80096158 through D_80096168. The compiler hoists D_800A4AA0 into s4. The guarded layout moves that relocation pair back to a1 at the call, removes the extra save and restore, and adjusts the stack offsets. It also schedules initialization, the minimum selection and the payload store. All 344 words then match ROM 0x3A2FC through 0x3A85B. Neighbor text and relocations are unchanged.

Raw and adjusted MIPS each agreed with retail across 672 deterministic cases with mocked helpers. Native GCC at -O0 and -O2 also passed all 672 cases. Tools commit `2ace1c92` adds 256 cases with an independent descriptor and motion model. All 42 linked regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `741fc6c884f142e419a0eab45a510a88b14d76e00cf101b12cced6a10405a037`. The prediction accounts for three symbol swaps and rotations of three and four symbols. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,380 / 5,513 (97.59%). Game 4,707 / 4,840 (97.25%). All 133 remaining differences are in Game with zero address drift.
