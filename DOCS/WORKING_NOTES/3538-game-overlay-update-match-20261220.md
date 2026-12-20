# Per-view overlay update

The frame loop in `game_45B80.c` calls `func_151814FC` at 0x1501938C when `D_800BEAC0` is clear. The routine takes no arguments and the caller consumes no result. The corrected void declaration leaves the caller object byte-identical.

## State transitions

The loop visits views zero through `D_80082FA0` inclusively. The actor effect takes priority. It advances the amount, applies the view-count thresholds, and uses an unsigned countdown and wrapping phase for a decaying oscillation. The missing-effect path forces the amount to one.

The tracking path chooses the actor coordinates or transforms a raised point through the selected matrix. Type 1 uses matrix 12. The update projects the point through `func_1517F814`, limits the lag to 15 horizontally and 11.25 vertically and applies the interpolation factor. It oscillates in the opposite direction, holds for 60 ticks and fades out. The ordinary fade checks its endpoint before adding the frame increment.

## Compiler and verification

The original 224-byte frame and four calls are present in the unguarded 496-word IDO body. The 62 ledger rows account for scheduling, branch displacements, and six constant offsets after two earlier literals absent from the compact pool. The native audit checks the literal bytes and independently maps every raw instruction to the retail schedule. Two state literals move to their use sites. Two branches copy their destination instruction into the delay slot and skip that instruction at the destination. The third delay slot uses a nop. All 499 words at ROM 0x1AE9AC through 0x1AF177 match. The 27 neighboring functions retained their bytes.

Tools commit `e16303c3` adds the probes. On Linux run `python3 -B tools/tests/game_overlay_update_151814fc_native.py /tmp/overlay.bin` followed by `python3 -B tools/tests/game_overlay_update_151814fc_guest.py /tmp/overlay.bin` with Unicorn. Native i386 checks passed at -O0 and -O2. The guest compared 1,500 paired runs through the retail call and delay slot with the retail sine routine. Matrix transformation and projection used controlled test doubles. The checks compared call arguments, overlay state, actor and effect bytes, preserved registers and stack restoration. Removing the missing-effect store failed the negative test. In-game visuals remain unverified.

Independent prediction, isolated Make and production agreed at ELF SHA-256 `da036160788cc834c73177b8741183fe9df41d943dfd583f0c7bb73fe3002966`. Checks preserved 5,925 other named functions, 1,454 other objects including the rebuilt caller, and 189,088 protected bytes. The host recompilation output already contains this function. No host files changed.
