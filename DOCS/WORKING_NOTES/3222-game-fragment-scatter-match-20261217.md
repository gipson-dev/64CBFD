# 3222 - Fragment scatter

`func_1518B6B0` scatters 3 to 10 fragments. Each fragment gets an angle, pitch, speed, radial offset, lifetime and rotation. After the loop the routine requests two RGB triples and submits one effect at the original coordinates using the shared `EffectDescriptor1518CA80` layout.

Retail calls at 0x150299B8 and 0x150BFB98 pass three floating coordinates, a byte slot and a zero context. The first loads the slot from the stack in the call delay slot. The second passes 255. The containing functions `func_150265CC` and `func_150BFA7C` remain unmatched. Verification replayed the retail argument setup and call sequences only.

## Match evidence

- IDO emits all 246 instructions directly in a 328-byte frame. No new word guards. The Makefile maps four float constants to `D_800A7400`. All 31 relocation sites and two zero alignment words were checked. Five link layouts matched independent retail assembly.
- All six provider slots match retail. Replay with simulated helpers covered all 246 instructions and all counts from 3 through 10 across 320 cases. Retail, raw IDO, padded and linked code agreed on ordered calls and initialized descriptor fields.
- Native 32-bit replay passed at -O0, -O2 and -O3 and detected six mutations. Hardware and gameplay remain untested. The sibling port's generated references were left unchanged.
- Private and ordinary Make produced the predicted ELF `a6b58a00d8d58b5c39af735e92cb4f5fa1f03f4bcc56d663eb59f4eda76e8bf4`. The comparison preserved 5,947 other named functions and 189,088 protected bytes. The private archive `target-qualified.zip` has SHA-256 `14493f7d2ff5b40874d1cf75ec3db053dd47bf5edeeb02adc5bd67ce02c64f0a`.

The recount gives 5,186 / 5,527 overall (93.83%) and 4,513 / 4,854 Game (92.97%). Another 65 matches reach 5,251.
