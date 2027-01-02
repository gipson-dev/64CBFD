# Timed ring update (2027-01-02)

Game routine `func_151BC64C` (`updateTimedRingEntries`) now compiles directly to all 82 retail words. Reading the owner's signed cursor and count in place recovers the register allocation and the cursor reload after the timer store. Comparing the incremented cursor against capacity in that order recovers the final branch. The reverse scan still fades near-expiry entries and publishes the current triple or zeros.

## Verification

- Compared raw IDO output and both relocations against the fitted function. Removing 29 guard rows left the fitted object identical. All 54 other raw bodies and the literal pool were unchanged.
- Ran the ring oracle against retail and bound candidate code for 2,068 existing cases plus all pairs of seven cursor positions at three timer values with count six, flags zero and tick one. All 2,215 passed. Execution visited 81 words. Word 11 follows the early return delay slot and both continuing branches skip to word 12. Static equality covers every word.
- Ran the native ring harness against the selected body at -O0, -O2 and -O3 with UBSan. Each profile passed 2,068 disjoint-storage cases and rejected nine mutations. Adapted the decrement and publication mutations to the new field expressions in the private harness.
- Compared the private link with normalized map paths and verified production Make against 1,502 retained object hashes including 1,454 linked objects. ELF, binary, production map and progress CSV stayed identical. All 5,919 linked routines and the US ROM match.
