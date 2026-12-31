# Dispatching pending record actors - 2026-12-31

[dispatchPendingRecordActors](../../conker/src/game/generated_13D350.c#L1376)
(func_15114188) computes the live record address directly in the final
flag clear. A callback can replace the record table during the actor
scan, so the clear must still read D_800DBEF4 after the loop.

Direct matches rose from 35 to 42 of 112 words. Seven guard rows were
removed and two expected words changed. The 64-byte frame and all 11
compact relocation sites stayed intact.

## Verification

- [Current build verifier](../../scripts/verify-pending-record-actors.py)
  checks fresh IDO output, all 70 remaining guard rows and relocations,
  the linked slot and the call at 0x150191B0 with its delay slot.
- A private driver reused the existing record actor mask dispatch tests
  with the new body, comparing retail, raw IDO, prior fitted and new
  fitted code. All 2,096 guest cases covered all 112 words in aggregate.
  The driver also ran 72 caller windows and 408 fault prefixes. Fault
  comparisons covered retail and the two fitted streams.
- Native tests passed 1,216 cases per profile at -O0, -O2 and -O3.
  All seven negative controls failed as expected at -O2.
- All 33 neighbors retained compact code and bindings. The fitted object,
  all 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
