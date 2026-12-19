# Note 3358 - Actor visibility by view

The call at 0x1502BE00 in `func_1502BD84` passes the actor slot in the delay slot. The function updates the visibility byte before the transform pass in Note 3357. It inherits visibility for attached actors. Otherwise it scales the model bounds, checks each view and issues commands 8, 9 or 10. The final depth callback `func_1502E9FC` only saves its arguments and returns in retail.

IDO emits the 144-byte frame and all 334 instructions. 300 match directly. The 34 guards reorder camera inputs, one command call and the view loop updates. The padder rejected both stale code and a stale relocation at +0x25C. All seven placements passed and all 37 neighboring functions kept their text and bindings.

Retail, raw C and guarded MIPS agreed on 2,048 cases entered through the actual caller instruction and delay slot with six controlled helpers. Each native 32-bit GCC build (O0 and O2) reproduced 155,648 bytes covering visibility, command bits, radius and helper traces. Mutations to the near threshold, range comparison, view mask and maximum depth were detected. Live rendering remains untested.

The independent image prediction includes the slot, its symbol size and a rotation of D_80096F00, D_800A0700 and D_800A0350 in the symbol and string tables. Both Make builds matched ELF SHA-256 `86618779a6b88217ebebe469b22705797dca6ee3fc6cb62f1d45e14dc85e84a3`. All 5,947 other functions and 189,088 protected bytes stayed fixed.

Total 5,320 / 5,526 (96.27%). Game 4,647 / 4,853 (95.76%).
