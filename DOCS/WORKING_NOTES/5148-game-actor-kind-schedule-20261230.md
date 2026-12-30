# Actor context dispatch

[func_1504ADD0](../../conker/src/game_77AD0.c#L293) dispatches the same
helper for IDs 0x77 and 0x28. Checking 0x77 first lets IDO place 0x28
in the frame pointer register at offset 0x68, matching retail directly.
The remaining guard at 0x6C now expects the 0x77 load. The other raw
instructions and all relocation sites in both compiler profiles stayed
unchanged. The ledger now has 38 guards for this function.

The six-byte fallback input is at the caller's stack pointer minus 16.
The raw and fitted routines both allocate 88 bytes and address the buffer
at offset 0x48 in that frame. The obsolete draft below the function used
an uninitialized pointer. It has been removed. The larger frame trial
from [Note 5147](5147-game-route-snapshots-20261230.md) remains excluded.

## Verification

- [Replay the actor context verifier](../../scripts/verify-actor-context-loop.py)
  with the US build present. It checks both frame and buffer offsets,
  the direct ID load, all 16 bindings, all 73 words and the caller window.
- All 908 guest cases, 90 caller cases and 644 SDK32 cases per profile
  passed at the applicable layers. Native profiles O0, O2 and O3 rejected
  all 15 negative controls. Helpers were simulated. The 725 interrupted
  accesses compare fitted and retail behavior only.
- Both IDO profiles were preprocessed, compiled and postprocessed in
  private builds. The final object matched the original byte for byte.
  Production Make preserved all 1,475 object hashes, the ELF, map,
  binary and progress file. The linked recount passed 5,919 functions
  with zero drift. The 67,108,864-byte US ROM retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
