# Target heading, segment trace and turn limit - 2026-12-22

## Actor command helpers

- func_15063390 looks up the target at the unsigned slot in actor + 0x222. It passes target X minus actor X and actor Z minus target Z to func_1505A630. The return is sign-extended from 16 bits. Both func_15065A5C and func_150639BC use it.
- func_150639BC subtracts the state angle and target heading from the facing angle. Retail stores the difference to D_800CC2B2 as a signed halfword before limiting it to the inclusive range from -16000 through 16000. The return also feeds func_15063A38.
- func_15063628 traces from the coordinates at state + 0x13C to those at state + 0x130 and passes the hit record at state + 0xB0. It then calls func_150636A4 to mark a hit actor. The only direct caller, func_150636F0, supplies zero as the second argument and discards the result.

## Verification against da665d74

All three IDO bodies match without new guards. The 29, 31 and 31 words in address order have three, two and three relocation bindings respectively. The owner preserved its existing second compile with -Olimit 5000 for func_15065A5C. The combined padded object matched before installation.

MIPS emulation ran 408 cases. Hooks checked the angle and trace interfaces, including all stack arguments. The linked hit handler executed on hits and misses. The 32-bit native sweep tested every 16-bit heading, both signed limits, all byte-sized target indices and trace ordering. It passed 393,216 top-level calls at two optimization levels and rejected ten deliberate changes. The two geometry regressions passed.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only these three language classifications changed in the aggregate and Game CSVs. The linked recount gives 5,581/5,581 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
