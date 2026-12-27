# Direct linked motion emission match

spawnLinkedMotionEffect (func_150F4570) builds a burst and copies its 40-byte motion state into the allocated object. The emitter and update callback share the LinkedMotion4570 definition in conker/include/linked_motion.h.

The second angle uses its own 6.2831855f literal under IDO. Keeping it distinct from the first angle preserves the D_800A1A70 address. Native builds read the mapped float. IDO now stores the cosine before calling sinf and reloads the angle in the delay slot. All 216 words and 31 relocation sites match after binding the literal. Both guards are removed. The stack frame remains 256 bytes.

## Verification

Run python3 -B scripts/verify-game-linked-emission.py in WSL. The verifier compares fresh IDO output to the padded slot and the linked bytes to retail. It checks the calls and delay slots at 0x150F512C and 0x150FAC80. The nine tests cover the linked emitter, pair dispatcher and sound callback. The emitter passed 32 guest patterns plus the connected func_150FAAEC case. The native fixture passed 32 patterns at -O0 and -O2. Services including allocation and trig are modeled. These checks do not establish live gameplay behavior.

The private object, including all five neighbors, was byte-identical to its predecessor. Both independent and production links matched the previous ELF. All 1,475 object hashes, map, decompressed image and progress CSV remained unchanged. Existing duplicate recipes and unrelated pointer warnings remain.

## Follow-up

A private scan of 1,959 constant combinations also identified func_1504A2B0 and func_150C16C0. Test their three- and five-float pools respectively. Neither candidate is credited here.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,452 remaining guards cover 1,093 Game, 57 Init and one Debugger function.
