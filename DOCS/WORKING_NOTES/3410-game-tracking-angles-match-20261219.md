# Note 3410 - Tracking angles

## Behavior and reachability

The routine uses a node pointer in a0. It targets the first actor's position with a 65-unit vertical offset, clamps yaw and pitch or returns to its home angles, then updates a shared sound countdown. Distance controls whether sound is submitted. The submitted volume stays at 32000.

No aligned direct J, JAL or pointer was found in the retail image. A scan for a split address using the same base register within 64 words also found no caller. The 52 bytes at 0x80089200 fit the limits layout and supplied test parameters. Their runtime association and the original caller remain unconfirmed.

## Byte comparison

IDO emits 344 words with the 96-byte frame. Raw output matches 237 words at their final positions. The 38 checked adjustments restore the pitch conversion register lifetimes, fold timer address calculations into halfword accesses, and adjust instruction scheduling, delay slots and branch distances. The complete 1,376-byte slot matches retail.

Tools commit `4b521356` tests the linked routine. The raw and retail MIPS builds each passed 1,024 cases against an independent model with controlled angle and sound helpers. Native 32-bit GCC passed those inputs at -O0 and -O2. All 24 regression tests passed. No live gameplay or hardware verification was performed.

The predicted, isolated Make and production ELF SHA-256 is `a7a53e10326f7637f90d261525439ae717e60f71d1d41d8b5568e1b52508080d`. The prediction accounts for nine symbol and string entries reordered in three groups, preserving addresses and metadata. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,362 / 5,513 (97.26%). Game 4,689 / 4,840 (96.88%). All 151 remaining differences are in Game with zero address drift.
