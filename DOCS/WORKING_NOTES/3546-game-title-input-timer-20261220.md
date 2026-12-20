# Title timer and opacity clamp

Tools commit `133396ab` advances [Note 3545](3545-game-title-input-fields-20261220.md) by 25 net words. IDO emits 563 words with a 64-byte frame. Both jump tables still agree. The calls to func_1504332C, func_15042D94 and func_1000E7A0 now land at zero-based words 375, 382 and 392. The guest test requires at least 318 matching words and allows displacement only at 53 and 94.

Decrement the signed halfword timer in place and read its stored value for the thresholds. The signed tick difference fits in 16 bits on both paths. The upper path subtracts 180 from a value in 181..32767. The lower path subtracts 60 from 61..180. Clamp opacity at zero before checking 255, as in retail.

Changing the mask access qualifiers did not restore the separate upper address load at 246. Keep the ordinary byte access. The next pass should investigate the exit branch at 43 and the compiler's placement of the roster address load. The two calls still land at 56 and 95.

The guest and native checks from [Note 3544](3544-game-title-input-layout-20261220.md) passed all 1,512 comparisons, both mutation checks and both optimization levels with controlled helpers. The isolated Make build preserved all 59 neighbors. The first table load at 0x75C now uses 0x8C2E0000. The isolated link matched the prediction, preserving 5,925 other functions and 189,088 protected bytes. Experimental ELF SHA-256 was `29fa6426620edae7c6a47ac5a0e4a6703addb1aae9b37bf30fab4ad35c2ab742`. The production image is unchanged. There are 245 differing words and no matching credit.
