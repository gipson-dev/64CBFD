# 3289 - Flight height

The table at 0x80086038 points to `func_150B1484`. During mode 14 the actor divides the vertical displacement by the estimated flight time and clears gravity. Other modes select height from a region record, player zero, a signed offset or a path point. Stunned actors skip height selection. The angle callback uses the movement angle saved before the update.

The D_800CC2E8 declaration now describes the Y coordinate at each 0x32C player stride. The existing store in `func_150B10F0` explicitly selects player zero and compiles identically. The movement provider `func_15056B08` remains unmatched.

## Match evidence

The 56-byte frame and 214-word slot match. IDO emits 111 words directly. The 103 guards reschedule the opening constants, actor and player address setup, move the velocity store out of a branch delay slot, adjust one branch displacement and rename temporary registers. All 20 relocation sites agreed at five link layouts. All four other functions in the object were unchanged.

Retail, raw C, padded C and the private Make image each passed 336 cases. The only unvisited retail instructions were duplicate constant loads at words 86 and 155. Native tests passed at -O0, -O2 and -O3 and rejected four mutations at -O2. Calls to external providers were simulated.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `abf2b591b9360334435dfb1f3ae60709fd1635acc2925d3b5267dfe4a6b67170`.
