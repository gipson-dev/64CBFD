# Vehicle steering and turret aiming - 2026-12-24

Converted `func_150ED748` in `conker/src/game/generated_11A680.c`. Two indirect calls in func_1504A730 can select the same word at 0x8008608C. Interaction 30 uses 0x1504AB2C and secondary index 32 uses 0x1504AC70. Both pass the actor pointer in a0. Note 3958 describes the table bases. The separate func_15022998 dispatcher checks only states 4 and 27.

The routine handles the driver's input and timer, tread motion, leading a moving target, and player turret controls. The camera ray can hit terrain or a closer opposing actor. The turret uses signed steering at +0x22B and separate signed joint angles at +0x2E4 and +0x2E6. The extended player fields and camera stride are local to this routine. The target lead is added and then subtracted in floating point as in retail.

## Verification

- Run `python3 -B scripts/verify-150ed748-turret.py` with IDO and Unicorn. The unguarded C passed 2,048 comparisons, 1,024 through each original dispatch block. Synthetic inputs exercised both pitch limits and both outcomes of the opposing actor flag. Tests compare helper arguments, actor and player records, turret state, controller data and shared input. Retail sine and cosine execute with controlled update, collision and aiming helpers. A reversed steering sign failed on case 1. These checks do not establish gameplay acceptance.
- Private 32-bit native tests at -O0 and -O2 covered signed steering, split tread speeds, target ranking, timer expiry, manual pitch clamping and closer actor selection. Both levels rejected inverted ranking and a changed pitch limit.
- IDO emitted 1,359 words with a 376-byte frame, 29 calls and 151 relocation references. The production compiler profile is unchanged. The guarded match uses 777 rows including 20 insertions and 20 omissions. The compiler and retail differ in register allocation, spill locations, branch delay scheduling and fall-through branches. Prioritize the driver input block and floating register allocation when reducing guards.
- Production Make rebuilt one owner. All 1,475 object hashes, ELF, map, binary and 189,088 protected data bytes were unchanged. All 5,914 converted functions match after linking. The guard table contains 97,762 rows and 4,111 C functions remain guard-free.
- The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The audit covers all 541 original slots. The remaining 137 assembly routines occupy 75,116 bytes.

One Game frame remains in the caller review queue. Check func_15000AD0 and its 39 interior data references. No host-port changes.
