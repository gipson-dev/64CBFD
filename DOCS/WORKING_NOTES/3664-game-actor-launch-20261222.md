# Actor launch origin and aim - 2026-12-22

## Mode and targeting behavior

All three direct calls to func_15063FA0 come from the pending action dispatcher in Note 3663. Mode 2 offsets the origin by 27 along the horizontal facing direction. Modes 3 and 6 lower it by 11 and increase the speed from 300 to 500. Mode 18 follows the default path. The routine uses the stored angles when no trace hit is available. With a hit, it calculates the horizontal distance and derives pitch and yaw from the hit coordinates relative to the launch point. The signed 16-bit pitch conversion precedes the call to func_1505A184.

## Verification against 37aa56e0

Grouping the horizontal offsets into a two-element array recovers IDO's original floating-point load allocation. The 142 instructions (568 bytes) match directly with fourteen relocations and zero new guards. The combined padded object preserved the neighboring pending-action switch and the command dispatcher.

The MIPS harness ran 300 cases using linked sine and cosine routines over 25 angles, six modes and both targeting paths. Controlled calls checked angle inputs, vector outputs and launch arguments. The native 32-bit harness tested all signed halfword mode values with and without a hit at two optimization levels, passing 262,144 calls and rejecting ten mutations. The pending-action and steering regression suites passed.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only the launch routine's language classification changed in the aggregate and Game CSVs. The linked recount gives 5,584/5,584 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
