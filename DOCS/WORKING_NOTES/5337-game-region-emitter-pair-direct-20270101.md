# Direct matches for region emission modes 3 and 4

| Native alias | Retail symbol | Words | Relocation sites | Guards removed |
| --- | --- | ---: | ---: | ---: |
| [emitRegionEffects](../../conker/src/game_39750.c#L35) | `func_1500D3AC` | 327 | 39 | 7 |
| [emitRegionModelEffects](../../conker/src/game_39750.c#L125) | `func_1500D8C8` | 368 | 45 | 7 |

Both emitters store the sampled height in field 0x34 before copying it to
0x40. Limiting the upper-distance temporary to the nearest-bound calculation
recovers the retail branch and its delay slot. Moving the sample declaration
above the mode 4 model table keeps the copy at its original stack offset.
The two functions preserve the original clock and random draw sequence.

The initial candidate screen skipped these functions because the raw IDO
object names the constant pool `.rodata`. Future screens should compare
candidate references to the unchanged raw object first, then verify
production bindings independently. [The verifier](../../scripts/verify-region-emitter-pair.py)
binds that section to the Makefile's `D_8009616C` and requires equal
instructions, addends and relocation sites with no ledger rows. The raw
owner retained its function layout, relocation map and five neighboring
functions. Only the 14 previously guarded instructions changed.

The guest suite checks the linked dispatch entries at 0x80082F34 and
0x80082F38 and runs 256 cases per mode. The native fixture uses the same
deterministic model with stubbed engine calls at -O0, -O2 and -O3. Each
profile passed all 512 cases, checking the sampling sequence, emission
count, 20 floating-point values per descriptor and selected model.
This does not establish visual acceptance on hardware.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
