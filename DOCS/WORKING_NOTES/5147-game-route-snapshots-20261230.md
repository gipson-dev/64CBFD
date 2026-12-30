# Record route snapshots

[func_150DE32C](../../conker/src/game/generated_10B7D0.c#L65) copies two
eight-byte tables before calling any helpers. It uses the saved record IDs
and tags for all eight iterations, but reloads the record base each time.
A nonzero tag selects an actor flag update. A zero tag selects the record
status helper.

Declaring the tag table after the index and cursor makes IDO use
`sp + 0x48` directly at word 8. The 96-byte frame and nine relocation
bindings are unchanged. All other words in the raw owner are unchanged.
The tag address guard was removed. The other 27 guards still handle the
copy setup and register allocation.

## Verification

- [Run the route verifier](../../scripts/verify-routed-record-status.py)
  under WSL with the US build present. It checks the guard positions and
  relocations, the 300-byte retail slot, 480 guest cases per stream and
  736 native cases at each of O0, O2 and O3. All 11 negative controls
  were detected, including live table reads and a stale record base.
- Private replay covered 75 guest words, 173 fault-prefix comparisons
  between fitted and reference code, 18 rebased cases and 40 cases
  connected to the original helpers. The collision result and SDK shift
  service were simulated. No direct caller was established by these tests.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and
  progress. All 5,919 converted functions matched with zero drift. The
  67,108,864-byte US ROM retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Other Game trials

The actor context loop at `func_1504ADD0` fell from 39 to 28 raw word
differences with an explicit limit, but the frame grew from 88 to 96 bytes.
That trial stayed private. Store order experiments in the float scale
matrix and the channel preset initialization trials did not reduce guards.
