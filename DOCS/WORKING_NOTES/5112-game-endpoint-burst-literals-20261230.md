# Game endpoint burst literals

[emitEndpointImpactBurst](../../conker/src/game/generated_1F2730.c#L180)
(`func_151C577C`) now emits 439 of 446 words directly after normal symbol
binding, up from 429 in [Note 4658](4658-game-endpoint-burst-draws-20261228.md).
The 408-byte frame, draw order and 51 relocations are preserved.
The earlier one-word velocity-store candidate was discarded.

The eight C float literals compile to a 32-byte pool. The retail data
starting at `D_800AAACC` has an additional 0.1f at offset 0x0C.
The spray and mist factors use offsets 0x00 and 0x10 respectively.
Five explicit LO16 guards add four bytes to offsets after the spray
constants. Two more guards retain the temporary register choices at
words 390 and 394. No retail data was rewritten.

Make runs the [pool check](../../scripts/verify-game-endpoint-impact-burst.py)
before padding. Run `python3 -B scripts/verify-game-endpoint-impact-burst.py`
from the repo root under WSL to check both the compiled and linked data,
guard set, parameter loads and full US function slot. The pool check rejected
each of eight single-literal mutations. The padder rejected all seven stale
word probes.

The private guest harness bound raw IDO to its own 32-byte pool. Retail,
raw and fitted execution agreed across 384 cases, including 128 through
the caller. Native -O0, -O2 and -O3 reproduced the archived 735,668-byte
trace and rejected flag and motion mutations. Helpers were simulated.

Only the owner object changed. Seven HI16/LO16 pairs now reference the
pool base plus the original byte offsets. All seven neighboring functions
and 1,474 other object hashes were preserved. Both links reproduced the baseline
ELF. The production map, binary and progress CSV also matched. All 5,919 converted
functions linked exactly with zero drift. The rebuilt 67,108,864-byte US ROM
matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
