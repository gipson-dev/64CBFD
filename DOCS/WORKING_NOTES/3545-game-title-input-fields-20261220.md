# Title menu field recovery

Tools commit `78c00b24` replaces byte indexing with a partial TitleInputView. The [previous layout](3544-game-title-input-layout-20261220.md) and both switch tables are preserved. The native harness checks fade at 8, actions at 32, page at 44, stick samples at 46 and 50, repeat counters at 54 and 58, mode at 62, submenu at 63, its prior value at 64 and the still unnamed byte at 65.

The four new retail matches at zero-based words 137, 151, 165 and 235 come from address addition operand order. Nine words changed and no prior match was lost. The candidate has 293 matches and 270 differences. All five displaced calls remain.

A structured exit branch moved the second displaced call back to word 94 but produced only 562 words and 84 matches. Reject that variant. Words 0 through 42 already agree. Focus next on the branch at 43 and on the horizontal inhibit mask store at word 248. Retail loads the upper address separately at 246 while IDO reuses t3, shifting the repeat logic.

Both tests from Note 3544 passed again, including all 1,512 guest comparisons, two mutation checks and native -O0 and -O2. The isolated Make owner preserved 59 neighbors. The predicted and actual isolated ELF agreed, with 5,925 other functions unchanged and 189,088 protected bytes exact. Experimental SHA-256 was `051d434036d141874290158545c3ce3136a252ac7edcd2c1c56ee401b25f364d`. The production ELF retained the digest recorded in Note 3544. No matching credit.
