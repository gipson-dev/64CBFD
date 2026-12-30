# Weighted channel callbacks

| Callback | Native alias | Valid counts | Guest cases | Native cases per profile |
| --- | --- | --- | ---: | ---: |
| func_1500B8F4 | emitWeightedVerticesState57 | 1-7 | 736 | 400 |
| func_1500BAB8 | emitWeightedVerticesState08 | 1-7 | 736 | 400 |
| func_1500BC7C | emitWeightedVerticesState21 | 1-6 | 640 | 352 |

Each callback reloads the three point pointers after a submission because
the publisher can change them. Expressing the edge interpolation inside
each coordinate lets IDO share the repeated calculation. Local copies keep
the channel, texture, loop limit and flags live across calls.

Each callback drops from 90 guard rows to three. Words 94 and 96 exchange
the vertex cursor copy and weight increment around the loop branch.
Omitting word 101 removes the C return load for count zero and moves
the final state relocation back one word. Retail supplies no defined
zero-count return. The callback tests cover only the positive ranges above.

## Verification

- [Replay the compiler and slot checks](../../scripts/verify-weighted-channel-states.py)
  under WSL with the US build present. All 114 raw words and five bindings
  per callback reduce to 113 retail words with the three documented guards.
  The other 79 sized owner symbols were unchanged.
- Private replay of the weighted channel guest fixtures checked retail,
  raw, fitted and linked code against the reference. All raw words ran.
  The SDK32 native fixtures used the current pointer array and shared
  expressions at O0, O2 and O3 with trapping UBSan. All 18 negative
  controls failed as expected. These tests do not establish gameplay.
- Production Make rebuilt game_36680. All 1,475 object hashes, the map,
  ELF, binary and progress file matched the baseline. All 5,919 converted
  functions match with zero drift. Debugger remains guard-free.
- The independent US ROM check passed for 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
