# Stack-dependent collision bounds in func_15044660

The sole direct Game call is at 0x150443F0 in func_15044380. The delay slot copies the actor from s2 into a0. The callee obtains dimensions from func_1507C3E0. States 0x2C, 0x2D and 0x2E skip the normal actor index calculation and load a3 from sp + 0x20 at 0x150446CC. This is 0x78 bytes below the caller's entry stack pointer. The test at 0x150447FC can use that word as a player index.

Run `python3 scripts/verify-15044660-bounds.py` with Unicorn installed. Each case starts at the caller entry with fresh memory, runs the dimension provider, and stops at the instruction after the call's delay slot on return. Both the retail and rebuilt decompressed images passed 20 cases each.

With state 0x2C, ID 0x25, water flag clear, actor float at +0x28 set to 1 and player count 2, the two output floats at 0x800CBDD8 and 0x800CBDDC depend on the initial stack word.

| Initial word | Extent | Center offset |
| --- | ---: | ---: |
| -1 or 2 | 80 | 120 |
| 0 or 1 | 160 | 80 |

Changing the water flag, float, ID or state individually made the control cases independent of the seeded value. This demonstrates an instruction-level dependency with synthetic inputs. Gameplay reachability of the combination remains open.

Keep the 156-word routine in assembly pending a reachability proof or a defined way to model the incoming stack value. Initializing the index to -1 changes two tested cases. Reading an uninitialized C local cannot guarantee retail behavior. The inventory still checks all 541 original slots, with 251 assembly routines and 113 frames available for further review. No conversion credit or guard changes.
