# Actor view vectors - 2026-12-23

func_1504CB98 passes the actor and current input to func_15121490 at 0x1504CD00 when the actor has no camera. This is the only direct Game call. The routine clears the active flag before testing button mask 0x10 and eight actor modes. It projects a target 100 units ahead, adds vertical movement to the origin only, and computes direction from pitch and yaw. The local view layout reads height as signed to match the retail halfword load.

## Compiler comparison

IDO reproduced all 154 instructions, 16 relocation bindings and the 88-byte frame without guards. All five functions in generated_14D110.c now compile from C. The four neighbors retain 222 guards. The padded object matched its baseline exactly.

## Checks

Retail, raw relocated and padded MIPS each passed 3,072 cases through the original call site using linked sinf and cosf. Tests covered all 256 modes, four button patterns and three sets of angles and heights. They checked state, six trig calls on active paths and nine vector components with tolerance 0.00004. Native tests with controlled trig results passed 1,024 cases at each of -O0 and -O2. Both builds caught changes to the button mask, mode list, height scale and vertical movement sign. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,769 existing word guards. All 5,800 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 251 assembly functions occupy 210,424 bytes, including 114 frames for further caller and ABI review.
