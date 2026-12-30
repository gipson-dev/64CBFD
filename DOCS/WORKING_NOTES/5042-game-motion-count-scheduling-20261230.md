# Game motion count scheduling

[func_15189A00](../../conker/src/game/generated_1B6DB0.c#L108) now finishes storing the request count before drawing the position fraction. IDO folds the jump to the adjacent label and leaves the delay slot empty. This removes the four guards at offsets `0x21C` through `0x228` from [Note 5038](5038-game-motion-emitter-scheduling-20261230.md). The 19 remaining guards cover proximity setup and the child pointer.

## Selection and verification

The private screen tested 1,198 placements across 36 Game functions where the control reproduced the guarded offsets. Of those, 697 retained the function size. A second placement before the proximity loop reduced the number of differences but introduced new ones. It remains outside production.

The complete owner compile confirmed that only words 135 through 138 changed. The emitter retains its 303 words, 328-byte frame and 31 relocations. The other three compiler functions were unchanged. Both the padded object and private link matched byte for byte.

The [emitter cases](../../tools/tests/test_game_motion_emitter_match.py) passed on raw bound and linked MIPS code. The 32-bit native harness passed 216 cases at each of -O0, -O2 and -O3. Floor, threshold and yaw mutations were rejected at each level. These checks model the random and creation helpers.

Production retained all 1,475 object hashes, the map, binary and progress CSV. All 5,919 converted functions match. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. No changes to retained assembly or the host port were required.
