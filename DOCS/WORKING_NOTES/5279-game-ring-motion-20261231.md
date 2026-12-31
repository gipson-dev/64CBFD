# Direct Game ring motion match - 2026-12-31

[updateRingMotionPoints](../../conker/src/game_1897A0.c#L80)
(func_1515C388) tests the signed count directly before integrating the ring.
The post-callback count test still requires a positive count. The direct
test fixed 20 words. Expressing the point address as the base plus a
signed byte offset fixed the remaining addu operand order. IDO emitted
all 107 words and four relocation sites directly, with a 64-byte frame.
All seven neighboring routines were preserved.

## Verification

- [The live verifier](../../scripts/verify-ring-motion.py) compares the
  compact object to the fitted object and binds both to the linked US
  slot. It checks selector 8 in the callback table and reads the actual
  dispatcher, append and removal routines from the US image.
- The execution model passed 7,495 cases across the three streams,
  176 access boundaries and 1,024 dispatcher cases. Retail word 96
  remained unvisited. No hardware floating-point claim is made.
- Tools commit 72551e9a uses offset 0x39 for the full-ring callback's
  decay byte so the native harness supports both field names. Native
  -O0, -O2 and -O3 passed 1,336 cases each. Four deliberate changes
  to the C implementation were detected.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
