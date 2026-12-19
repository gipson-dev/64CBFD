# Note 3338 - Projectile motion and impact handling

The actor update dispatches by type, applies motion, detects plane crossings and contacts, and handles impact effects, removal and fading. Type 0x42 interpolates X and Z along the last movement segment when it reaches the clearance plane. Preserve the zero vertical travel case. The original image contains the function pointer at ROM offset 0x22AB58. No direct JAL was found. The dispatcher remains unidentified.

## Compiler and object

The prior 485-word body used a 152-byte frame. Restoring case order, simplifying temporaries and moving the velocity update brought the frame to 136 bytes. The compiler emits 484 words. The existing padder applies 63 checked entries, including one unchanged insertion anchor. Four insertions account for two scheduling nops, a second floating zero and a halfword load in a branch delay slot. The other edits adjust instruction order, register choices, commutative operands and branch targets. The guarded slot matches all 488 retail words. All 47 relocation sites were checked across seven link placements. Deliberately stale instruction and relocation entries failed at +0x174.

## Verification

The guest harness compared the unpatched IDO instructions against retail in 4,096 seeded cases covering types 0x1F, 0x35, 0x42, 0x4E, 0x88 and the default path. It compared actor memory, helper order and the effect global. All 19 helpers were simulated and reached. Native 32-bit O0 and O2 reproduced 15 observed fields per case. Mutating the clearance, lifetime decrement, fade or effect constant changed the output. This does not establish live gameplay behavior.

Both Make builds matched the independent prediction including the symbol size increase from 1,940 to 1,952 bytes. ELF SHA-256 `f188eeed3dc85a7daa20c114aac6ae806e71855a59fe2153d4e22e9620fa9521`. The other 1,454 objects, 5,947 unrelated functions and 189,088 protected bytes stayed fixed. Repeat dry run planned zero compiles.

Total 5,300 / 5,526 (95.91%). Game 4,627 / 4,853 (95.34%). Zero address drift.
