# Vertex cursor scheduling

Holding the publisher result in `nextIndex` until after the weight pointer
advances lets IDO copy the cursor in the loop branch delay slot. All four
emitters now use the same interpolation expressions. Reloading all three
point pointers on each iteration preserves publisher mutations.

| Function | Guard rows before / after | Guest cases | SDK32 cases per profile |
| --- | ---: | ---: | ---: |
| func_1500B1F4 (emitInterpolatedVertices) | 88 / 0 | 1,312 | 688 |
| func_1500B8F4 | 3 / 1 | 736 | 400 |
| func_1500BAB8 | 3 / 1 | 736 | 400 |
| func_1500BC7C | 3 / 1 | 640 | 352 |

The first emitter matches all 111 words and three bindings directly for
counts 0 through 12. The three state callbacks still omit the C load at
word 101. Retail leaves the zero-count return undefined for those callbacks.
The positive count domains in [Note 5144](5144-game-weighted-channel-states-20261230.md)
still apply. No new converted function or gameplay credit is claimed.

## Verification

- [Replay the four slot checks](../../scripts/verify-weighted-channel-states.py)
  under WSL after building the US image. Each branch, delay slot, ledger
  entry, relocation and linked retail slot is checked.
- Private guest replay covered every raw word and compared retail, raw,
  fitted and linked execution with the reference. SDK32 native replay
  used the pointer-array fixtures at O0, O2 and O3 with trapping UBSan.
  All 24 negative controls were rejected.
- The remaining 78 sized owner symbols were unchanged. Production Make
  preserved all 1,475 object hashes, map, ELF, binary and progress file.
  The linked recount passed 5,919 of 5,919 with no drift.
- The independent 67,108,864-byte US ROM check passed with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
