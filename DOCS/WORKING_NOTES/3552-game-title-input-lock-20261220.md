# Controller lock and loop entry

Tools commit `c56682a6` adds scoped Unicorn memory hooks to the guest test from [Note 3551](3551-game-title-input-mask-20261220.md). Run `python3 -B tools/tests/game_title_input_151de8f0_guest.py` with the dependencies from Note 3544.

For every port, the action halfword is cleared before reading D_800E0B96. With neutral input and lock zero the controller reads are Y, Y, X, X, buttons, Y, X. Every nonzero lock suppresses those reads even with active input on all four ports. The final shared-action copy reads port zero. In both test setups the four low inhibit bits clear and the upper bits survive.

All 256 values passed independently on retail and candidate. A separately compiled locked-path volatile stick read preserved the compared outputs but failed the access trace at lock 1. The existing 4,632 comparisons and three other mutation checks passed. Native multi-frame and 196,608 timer cases passed at both optimization levels.

The fresh full-owner callback bytes equal the prior private build. The branch at word 300 still returns to word 110 instead of 109. Changing the exit to a structured conditional restores that target but leaves a 562-word function. The best full-length controller pointer variants tested preserved only 105 of the protected 176 input words. Do not adopt those variants.

The first missing instruction is associated with the lock branch. Retail uses a branch-likely at 112 with a menu pointer load in the delay slot. IDO computes the six-byte controller stride across an ordinary branch. The traces establish that this earlier arithmetic does not read locked input. Investigate the scheduler's motion of the stride across the branch before trying more equivalent pointer expressions. Production remains unchanged and the 167 differing words are still open.
