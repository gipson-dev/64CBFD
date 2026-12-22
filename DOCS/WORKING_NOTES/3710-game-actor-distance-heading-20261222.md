# Actor distance and heading - 2026-12-22

func_1505DF10 reads the requested actor from D_800CC2D0. It writes the signed height difference before calling func_1505A630 with target X minus actor X and actor Z minus target Z. It then writes the squared horizontal distance and returns the full squared distance. The return expression adds the squared terms in X, Y, Z order to preserve single-precision rounding.

The 51 words match directly with three relocations and no guard. The MIPS tests exercised the JAL and delay instruction at 0x1505DC10 in func_1505DADC and 0x1505DE5C in func_1505DDA8 with prepared inputs. They checked 4,096 calls spanning all 26 slots, including the linked heading routine and all outputs. Another 1,024 searches through func_1505DDA8 checked the radius boundary and empty heading sector. Native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,651 converted functions matched with zero address drift. Of these, 3,945 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
