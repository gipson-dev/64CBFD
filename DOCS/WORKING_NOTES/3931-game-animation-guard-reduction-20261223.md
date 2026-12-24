# Animation callback guard reduction - 2026-12-23

Two existing C bodies in game_981E0.c now need eight fewer expected-word guards. The linked image is unchanged.

- Event 0x88, func_15073A50. Naming the masked release command keeps its second read after the immunity store and reproduces the item and original payload spill offsets. IDO matches 56 of 58 words. The prologue and epilogue still allocate and release 48 bytes where retail uses 40. Two guards remain.
- Event 0x8A, func_15073B38. Narrowing the signed high-byte extraction through u16 before storing the low byte reproduces the tail register allocation. All 60 words and their bindings match directly. The field remains u8. See Notes 1922 and 1924 for the original recovery and corrected event number.

## Verification

A local Unicorn probe entered the animation table lookup at 0x1506AEB0 with prepared registers. The retail, relocated raw and production routines agreed on 512 cases per event. These exercise all flag bytes, occupied and empty slots, heading wrap, and both height paths. The release helper was modeled and changed the global command to test retention of the original payload. Freestanding 32-bit native runs at -O0 and -O2 passed and detected mutations to the mask and flag shift. These checks do not cover the Training Gargoyle scene in gameplay.

The production rebuild preserved all 1,475 object hashes, ELF, map, progress files and 189,088 protected Game bytes. The independent US ROM check matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. All 5,875 converted functions remain linked matches. Guard rows fell from 96,146 to 96,138. Of the C functions, 4,076 have no guard row.

## Projectile follow-up

For func_15073FA0, 256 local pointer and speed variants included 425-word candidates. Those candidates emitted fewer owner-pointer relocations than retail. Keep the assembly provider and the behavior-tested 433-word private candidate from Note 3930. Investigate why IDO materializes the address of D_800D154C across calls instead of loading the pointer directly.
