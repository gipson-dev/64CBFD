# Effect cleanup callback signatures - 2026-12-24

The six [cleanup callbacks](../../conker/src/game/generated_1BA1D0.c) previously declared integer results despite falling through without returning a value. Four also passed an integer to a pointer parameter, producing four IDO 712 warnings. The dispatch tables and the common handlers agree on these signatures.

| Selector | Callback pair | US pointer slots | Signature |
| --- | --- | --- | --- |
| 32 | `func_15190840`, `func_1519086C` | 8008BB50, 8008BB54 | `void (struct102 *)` |
| 33 | `func_1518E4CC`, `func_1518E4F8` | 8008BB84, 8008BB88 | `void (struct102 *)` |
| 37 | `func_15190464`, `func_15190490` | 8008B29C, 8008B344 | `void (struct225 *)` |

[Effect dispatch](../../conker/src/game_1944C0.c) uses the first byte as an index with a 52-byte stride from 8008B4D0 and 8008B4D4. [Record dispatch](../../conker/src/game_18D770.c) indexes two pointer arrays at 8008B208 and 8008B2B0 using byte +0x12. Both paths pass the same pointer through local cleanup and the common handler. No caller consumes a return value.

## Verification

- [verify-effect-cleanup.py](../../scripts/verify-effect-cleanup.py) runs the four linked dispatchers through all six retail slots in Unicorn. It covers 16 paths with two stack alignments, the optional type 37 pre-call and the real linked-state clear. Other helper calls use controlled stubs that overwrite the argument register to test pointer restoration. All 66 callback words were exercised. Native SDK32 tests call through typed pointers at -O0, -O2 and -O3 with helper stubs. These checks do not establish gameplay behavior.
- IDO emitted four 712 diagnostics before this change and none after it. All compact function bodies and ordered relocation bindings were preserved. All 1,475 object hashes, the linked ELF, map, binaries, progress files and 189,088 protected Game data bytes were unchanged. The Make dry run was current.
- The 541-slot inventory retains 136 assembly functions. All 5,915 linked C functions and the complete 67,108,864-byte US ROM matched. SHA-1 was `4cbadd3c4e0729dec46af64ad018050eada4f47a`. All six callbacks already matched without guards, so this correction adds no matching credit.
