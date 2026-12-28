# Game rotated path offset - 2026-12-28

[writeRotatedPathOffset](../../conker/src/game_A28B0.c#L1146)
(func_15078544) now reads all three coordinates and heading through the
indexed actor table. Dropping the temporary target pointer lets IDO
schedule the three words at +0xAC through +0xB4 directly. Helper calls
and output store order are unchanged.

The raw function matches all 600 bytes and 31 relocation sites with an
80-byte frame and no padding. Of 210 owner symbols only this raw function
changed. The verifier requires zero guards and retains the stale actor
pointer only in its negative control.

- 348 guest cases per body and 138 dispatcher executions with 126 calls.
- 333 native cases and 14 rejected mutations per UBSan profile at O0, O2 and O3.
- 1,475 production objects and 20,292 symbols checked. The linked ELF
  stayed identical and 5,919 of 5,919 converted functions match.
- The complete 67,108,864-byte US ROM passed SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.
