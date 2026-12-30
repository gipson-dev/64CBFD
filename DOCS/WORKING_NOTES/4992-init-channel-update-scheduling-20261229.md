# Init channel update scheduling

[updateAudioChannelSlot](../../conker/src/init_B1B0.c#L975)
(`func_1000D2F8`) promotes a pending child when the previous sound ends.
After promotion it submits nonzero values from the 16-byte table, reloading
the active slot before clearing each submitted byte. A helper can replace
the slot during the call.

The explicit loop condition recovers 37 words elsewhere in the routine.
Two new guards at offsets 0x298 and 0x29C preserve the retail comparison
against 16. IDO emits a less-than test and retail uses inequality. The
counter starts at zero, increments once per iteration and cannot skip 16.
The net reduction is 35 guards. IDO emits 202 of 280 words directly with
the same 64-byte frame and 34 relocation sites.

## Verification

Run `python3 scripts/verify-init-channel-update.py` with the US build.

- The caller at 0x1000D940 passes indices 0 through 2. The verifier checks
  the caller window, complete linked body, raw differences and ledger.
- The 1,920 guest fixtures compare callback order, arguments and channel
  memory for retail and unpatched IDO. All modeled helper targets ran.
  Cases include absent entries, failed starts, child promotion, sparse
  and full parameter tables, and a slot change during submission.
- Native SDK32 O0, O2 and O3 each ran 102 cases with modeled helpers
  and rejected both a shortened loop and a stale write to the old slot.
  Native runs disable strict aliasing for the existing bit reinterpretation.
  These tests do not establish playback quality.
- The private padded object and independent ELF matched the baseline.
  Production preserved all 1,475 object hashes, ELF, map, binary and progress.
  Existing pointer diagnostics elsewhere in init_B1B0.c remain.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,742 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
