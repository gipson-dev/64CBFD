# 3323 — Actor axis response

`func_15059140` calls `func_150511E8` at 0x150592A8. The recovered routine queries raw axes through `func_1510F820`. That helper leaves the rate slot untouched. Each path to `func_1505A250` supplies its own rate. Bit 20 enables a second query and a turn blend using `func_1505210C`. Bit 19 controls the subsequent step on the active path.

Types 40 and 119 use alternate scales. Outside the dead zone each component clamps independently to ±1. For type 119 a clamp also reduces horizontal speed above 15 and sets the run timer to 6 when below 8. The step rate uses the clamped magnitude before scaling.

IDO emitted a 112-byte frame and 220 words. **129 words match directly**. The other 91 use expected-word guards for register allocation, temporary stack locations, constant loads, scheduling and branch delay slots. Eight guards touch relocations. Removing the spare float shrinks the frame to 104 bytes. The padder rejected both a stale word and an incorrect binding. Five paired links matched across symbol biases.

A symbolic comparison checked conditions, calls, actor writes and restored stack state across 657 suffix traces from words 64, 92 and 202, including infeasible combinations. The first 64 words match directly. Retail and raw guest execution agreed on 4,096 fixtures. Native builds at -O0 and -O2 reproduced the same trace and state digest. Retail reached 214 words. The unsigned byte load precludes words 102–104, and the branch layout bypasses 125, 143 and 160. Helpers were simulated. Gameplay remains unverified.

All 57 other owner functions, 5,947 other checked ELF functions and 189,088 protected bytes were unchanged. The independent prediction, isolated Make and production build agree on ELF SHA-256 `a0fde496d2f4abb59de23fa9dc6eb3e06ab7d45f91746dd1981a2cff5990a1b3`. The regression suite passed 770 tests.
