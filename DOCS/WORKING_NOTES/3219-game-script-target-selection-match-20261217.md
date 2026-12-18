# 3219 - Script target selection

`func_15130230` dispatches slot 7 of `D_80089670` through the pointer at 0x8008968C. The callback checks script 0x503C before handling the actor's current state. In the selection path, the first successful query from 0x4024 through 0x4027 sets `D_80088710`. If none succeeds the previous target survives. A value of 999 suppresses submission. Otherwise the script receives the low 12 bits of the target.

The last three queries control flag 0x100 at actor offset 0x5F0 and the slot 3 transition. An active result and a target other than -1 select the request path. The release path restores the channel from offset 0x23D on success.

## Match evidence

- IDO emits 246 instructions with a 48-byte frame. The 27 guarded words change register fields only. The padded function, 40 relocations and two zero alignment words agree with retail. Five link layouts passed.
- The original dispatcher and all six helper slots match. The MIPS replay used simulated helpers for 2,048 cases. Retail, raw C, padded and linked code agreed on helper arguments, call order and public writes. Coverage reached 245 of 246 words. The skipped instruction at 0x150B6B6C follows an unconditional branch and its delay slot.
- Native 32-bit C passed at -O0, -O2 and -O3. All six mutations were detected. Hardware and gameplay remain untested.
- Private and production Make matched the independent image prediction. The audit checked 1,455 objects, 5,947 unchanged neighboring functions and 189,088 protected bytes. Production ELF SHA-256 is `e9d539294d669539192ad93ce3b7e86b5252654d1a27c9bab67763a0f0d8e8fc`.

The recount gives 5,183 / 5,527 overall (93.78%) and 4,510 / 4,854 Game (92.91%). Another 68 matches reach 5,251.
