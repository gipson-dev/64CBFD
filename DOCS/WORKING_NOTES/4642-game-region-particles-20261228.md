# Game region particles - 2026-12-28

[emitHeightSampledRegionParticles](../../conker/src/game/generated_1D2B10.c#L57) (func_151A5660) now emits 368 of 403 words directly. Switching on the masked mode, explicitly masking the two random angles to eight bits and calculating the upper bound first in the default case removed 12 guards without adding or rewriting any rows.

## Remaining guards

The remaining 35 words cover two commuted floating-point multiplies and height sampling. Keep each random draw sequenced before its radius reads. An inline expression left operand evaluation order unspecified. Moving the query write outside its conditional also risked changing what a provider retaining the query pointer could observe.

## Verification

Run [verify-region-particles.py](../../scripts/verify-region-particles.py) in WSL after building the US image.

- The current 264-byte frame and 36 relocation sites were checked against the built owner. The 14 neighboring functions and their bindings were unchanged.
- The opening model covered seven paths. The iteration model covered 42 paths with the two floating-point multiplies projected to retail operand order. The height provider return-range check confirmed the byte narrowing is lossless.
- The guest oracle passed 793 cases. The connected caller passed 384 cases per stream. The native SDK harness passed 764 cases each at -O0, -O2 and -O3 and detected eight deliberate changes. These checks do not model hardware exception state or establish gameplay behavior.
- The fitted owner, all 1,475 production objects, ELF with 20,292 symbols, map, binary and progress CSV remained identical. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent reproduction matched all 67,108,864 bytes of the US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger now has 82,631 rows across 964 functions (908 Game, 55 Init and one Debugger). This reduction adds no compiler-only function credit.
