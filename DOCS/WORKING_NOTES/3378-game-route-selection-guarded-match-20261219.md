# Note 3378 - Actor route selection

The callback table entry at 0x80086A78 (ROM 0x22B538) points to `func_15077508`. No direct retail JAL was found. The routine uses the active actor and global route state. Outside mode 1, reaching the goal clears the halfword at +0x216, sets bit 0x800 and returns. A path with fewer than two entries cannot receive a new destination.

Mode 1 scans five links, ignoring 0xFF and the previous node. It keeps the lowest random score, preserving the first candidate on ties. If none qualifies, it sets bit 0x800 and falls back to the previous node. After a successful coordinate lookup, the routine updates the previous and current node fields. It applies a perpendicular offset only when horizontal distance exceeds one, then truncates the destination coordinates into path slot one.

## Verification

IDO emitted 250 words with 159 direct matches. The ledger checks 91 words covering register choices, spill slots, comparisons and instruction order. The initial previous-node comparison produces the same empty choice on both paths. The distance branch uses a shared X reload in retail in place of duplicate reloads on the compiler's two paths. No instruction count change was needed.

The unadjusted guest routine and retail agreed on helper calls, arguments, actor fields and destination outputs for 864 cases. The test reached 246 of 250 retail words. Word 85 is the delay slot of a repeated sentinel test. Words 170 through 172 handle negative conversion input after an unsigned byte load. The 32-bit native harness passed the same cases at -O0 and -O2 using the actor halfword layout explicitly. Route lookup, coordinates and random values were modeled. Gameplay remains unverified.

Tools commit `0620ad99` checks the callback pointer and installed slot, reverses all 91 guard rows and replays the comparisons. The independent prediction, isolated Make and production ELF agreed at SHA-256 `3a06be41e012b166b3c8ebace64ae988575869b88ffb8f9d294a23d78f3b3d71`. Only the 1,000-byte target slot at ROM 0xA49B8 and its symbol size changed. The checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected data bytes.
