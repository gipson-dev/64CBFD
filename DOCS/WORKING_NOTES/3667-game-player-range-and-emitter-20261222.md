# Per-player ranges and emitter - 2026-12-22

## Game slice 200930

| Function | Instructions | Relocations | Direct calls | Purpose |
| --- | ---: | ---: | ---: | --- |
| func_151D5334 | 52 | 3 | 10 | Submit the position and three range parameters to func_15164F0C for each player. |
| func_151D5404 | 68 | 5 | 16 | Draw one shared value and allocate a separate masked record per player. |
| func_151D5514 | 77 | 15 | 9 | Build a line emitter descriptor and pass it to func_1514FCE8. |

The extracted image has no absolute pointers to the three entries. Shared callers include func_150DECC0 and func_150E0870. The two loops reread the highest player index after calls. In func_151D5334 the third argument to the assembly dispatcher is a 32-bit guest address. It points at a 24-byte range, matching the dispatcher's copy size. Declaring the index before the range restores the stack position.

The allocator wrapper takes signed halfwords for the base and spread. It uses one unsigned remainder even with no active players. A spread of -1 would divide by zero and is outside the tested inputs. Each allocation uses slot 255 and context 0 regardless of the incoming arguments. On success the 28-byte payload goes at record offset 0x18. The final three bytes are padding. An unused stack word preserves the payload location. The emitter descriptor follows the layout in generated_1045D0.c and loads seven float constants from retail data.

## Verification against 457625f8

All three raw bodies match with relocations alone. The combined padded object and all 1,475 production object hashes stayed unchanged. Make preserved the ELF, map, guard CSV and 189,088 protected bytes. Only the three language tags changed in the aggregate and Game progress files.

Controlled MIPS calls covered 3,072 cases including player count changes, allocation failures, mask and payload checks, and the 89 initialized emitter bytes. Native 32-bit builds passed 393,216 calls across two optimization levels and rejected 16 mutations. Prior effect, actor frame, dispatcher, launch and steering regressions passed. This establishes the guest call behavior without visual or hardware acceptance.

The linked recount is 5,589/5,589 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or guard changes were required.
