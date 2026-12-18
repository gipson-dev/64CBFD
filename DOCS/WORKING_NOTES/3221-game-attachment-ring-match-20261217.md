# 3221 - Attachment particle ring

`func_1506F0C4` and `func_1506F0F0` pass the current actor and selectors 0 and 1 respectively to `func_150C1260`. Those select attachment 13 or 17. The radius is 80 times the mean of the horizontal and vertical scales. After two effect calls, the routine emits 5 to 12 particles and writes the actor's ground height to each successful allocation.

The original reads scale before testing the actor pointer and only initializes the joint for selectors 0 and 1. The C preserves these preconditions. The missing-model path is valid and returns without requesting effects.

## Match evidence

- IDO emits 254 instructions in a 312-byte frame. Four guards exchange f16 and f18 for coordinate calculations. Three change the model pointer register and null branch. The raw branch loads the return address in its likely delay slot. Retail shares the epilogue reload and copies the model pointer in the delay slot.
- The Makefile maps five contiguous float constants to `D_800A01D0`. The padded function has 26 relocation sites, including 16 calls. Five link layouts matched the independently assembled retail routine, including low-half carry changes. The two zero alignment words also match.
- Both callers and all seven providers match retail. With provider calls simulated, 320 cases agreed on call order, arguments, initialized descriptor fields and effect writes across retail, raw IDO, padded and linked code. Both missing-model exits and all counts from 5 to 12 were exercised. Only words 33 and 34 for other selectors were skipped.
- Native 32-bit replay passed at -O0, -O2 and -O3 and caught six mutations. Hardware and gameplay remain untested. The sibling port's generated references were left unchanged.
- Private and ordinary Make produced the predicted ELF `95c6619491a55e909c1cc7937178fc48cfae209d27baff34bf6adbb6ce15c55b`. The comparison preserved 5,947 other named functions and 189,088 protected bytes. The private archive `target-qualified.zip` has SHA-256 `449a5407f04628e9c26aacc030e59820cc050c4b883cd1549e9a58f72d858714`.

The recount gives 5,185 / 5,527 overall (93.81%) and 4,512 / 4,854 Game (92.95%). Another 66 matches reach 5,251.
