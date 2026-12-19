# Note 3359 - Actor joint bounds

The call at 0x1502BE14 in `func_1502BD84` passes the actor pointer in the delay slot. Its corrected void declaration and typed argument leave the caller object byte-identical. The recovered routine uses a model-selected joint to calculate the center, top, two endpoints and a signed normal. Without a matrix or model it uses the actor position and seven eighths of the signed first output of `func_1507C3E0`, with integer truncation toward zero. That helper remains unmatched and receives no credit.

The 352-word slot spans 0x1503A08C through 0x1503A608 inclusive. IDO emits the 112-byte frame and 282 directly matching words. All 70 expected-word guards change only integer register fields. All eight relocations are unchanged. The padder rejected a stale instruction at +0x40 and all seven link placements passed. All 18 other functions in the object retained their text and bindings.

Retail, raw C and guarded MIPS agreed on the complete actor and helper trace in 4,096 cases entered through the real caller JAL and delay slot. Controlled helpers covered 3,122 model checks and 886 fallback calls. The other 88 cases returned for ID 255. Native 32-bit GCC at O0 and O2 reproduced 102,400 bytes per run. Mutations to the normal, fallback height, endpoint and top were detected. This does not test the live scene or the unmatched helper implementation.

The independent image prediction changes only this slot and its symbol size. Both Make builds matched ELF SHA-256 `931d50f03154835ba4dc369b5f578cb8ece557ea8c8612dd20983979d22543cb`. All 5,947 other functions and 189,088 protected bytes stayed fixed.

Total 5,321 / 5,526 (96.29%). Game 4,648 / 4,853 (95.78%).
