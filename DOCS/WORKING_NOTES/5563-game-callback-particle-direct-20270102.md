# Callback particle record matches directly

The IDO build of `createCallbackParticleRecord` (`func_151B7328`) now
converts the destination of the second memcpy through a 32-bit address.
This selects the retail header reload register after the first copy.
Native builds keep the full pointer. The three guards at word indices
53 through 55 are gone. All 212 words and 19 relocation sites match,
with the same 256-byte frame. The other 16 functions in the object
are unchanged.

The verifier now requires direct output for both callback streams.
See [Note 4556](4556-game-actor-callback-particles-20261227.md) for
the original recovery. Each callback stream passed 448 guest and 64
parent cases. The actor passed 608 guest and 64 parent cases. The
32-bit native callback harness passed 2,048 cases per profile at -O0,
-O2, -O3 and -O2 with LTO and rejected eight mutations per profile.
These checks cover neither 64-bit gameplay nor console hardware.

Production retained all 1,502 object hashes and the linked ELF, binary,
map and progress file. The US ROM matched all 67,108,864 bytes.
Game has 4,599 direct functions and 647 guarded. Overall 5,234 of
5,919 are direct, leaving 94 to reach 90%. The 685 guarded functions
use 64,791 rows.
