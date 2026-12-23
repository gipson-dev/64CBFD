# Animation launch angles - 2026-12-23

func_1506CE6C has two entry paths. Animation event 11 calls it through D_800863FC[11] at 0x1506AEC0. The only aligned direct Game call is at 0x150704DC in func_15070300. The launch command comes from D_800D1580 independently of the event index.

## Direction and command handling

Commands 5, 9 and 10 use the transformed forward vector of joint 3. Without the matrix, the callback keeps the actor heading plus a quarter turn and the initial 45-degree pitch. Other commands use camera mode 0x100 or the negated signed actor pitch. Command 3 overrides the direction and takes an explicit origin from the first actor's state. The final call to func_1506C460 receives the horizontal component and negated vertical component.

## Compiler and neighboring data

IDO emits 287 words, a 160-byte frame and 34 relocations. There are 121 guards for stack placement, instruction scheduling, register allocation and table binding. No instructions were inserted or omitted. All 18 switch destinations matched after rebasing the raw table.

The new 72-byte compact table moved existing constants and switches. The previous 14 and 81 destinations still match both their prior values and retail. The six neighboring float words are unchanged. Eight existing LO16 expectations moved by 0x48. One additional guard restores the original table base in func_1506DE84.

## Verification

The private harness under conker/build/asm-3927-private exercised commands 0 through 19 across 64 state combinations. It ran the retail table dispatch or the direct call and delay slot. It modeled the matrix, angle, vector and final launch helpers. All 1,280 cases agreed across retail, raw and padded MIPS and native 32-bit -O0 and -O2 builds. The 93,312-byte trace captured helper arguments, including the optional origin. Both native builds rejected mutations to the joint and command 17 variant. Gameplay remains untested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,874 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 177 remain in assembly totaling 138,184 bytes.
