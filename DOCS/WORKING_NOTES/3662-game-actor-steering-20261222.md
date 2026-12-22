# Actor steering - 2026-12-22

## Command behavior

All eight direct calls to func_15063A38 come from func_15065A5C. The dispatcher passes either 0x2010 or 0x10. No selected button means the helper returns zero without touching the actor or steering state.

On activation the command uses signed stick X scaled by 200, or the target heading difference from func_150639BC when the flag at state + 0x84 is set. It sets D_800CC2B4 to 12.0 and integrates the turn using signed division by 2000. The sum wraps to a signed halfword before clamping. If the limit of 9000 in either direction is exceeded, the excess changes both the facing and movement angles. The helper stores the limited value in state + 0x12 and returns one.

## Verification against 6accd686

The 75 IDO words (300 bytes) match with eleven relocations and no new guards. The complete padded object matched, including the separate -Olimit 5000 dispatcher build. The 1,680 MIPS cases used both masks, four tick values, signed stick limits and seven initial angles. The target path ran the linked turn limiter with a controlled angle result. The 32-bit native tests swept every signed initial angle across inactive, stick and target modes at two optimization levels. All 393,216 calls passed and ten mutations failed. The preceding heading, trace, turn and direction tests passed again.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only the steering routine's language classification changed in the aggregate and Game CSVs. The linked recount gives 5,582/5,582 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
