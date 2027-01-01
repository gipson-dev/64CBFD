# Render-list descriptor setup

The [render-list parent](../../conker/src/game_1944C0.c#L276) and
[node-range walker](../../conker/src/game_1944C0.c#L1022) both initialize
the descriptor and column on the line that opens the do loop. Keep
these lines together. Splitting them makes IDO reorder four words
in each setup. The C tokens and function signatures are unchanged.

The [verifier](../../scripts/verify-render-list-setup.py) compiles the
current owner and checks the remaining words and bindings against the
ledger, direct setup offsets, frames and linked retail slots.

| Function | Direct setup offsets | Frame | Guards before / after |
| --- | --- | ---: | ---: |
| func_151674F8 | 0xAC through 0xB8 | 144 | 91 / 87 |
| func_15169070 | 0x8C through 0x98 | 88 | 20 / 16 |

## Verification

- The parent passed 1,352 raw versus retail guest cases and 1,352
  native cases per profile. All 20 negative controls were detected.
  Six complete callers exercised all 14 direct call sites over 203
  cases with 530 parent invocations per stream.
- The walker passed 1,858 cases each on raw and fitted streams, plus
  1,206 native cases and 12 negative controls per profile. The three
  caller windows ran 360 times across raw, fitted and retail bodies.
- Native profiles were -O0, -O2 and -O3. The tests use bounded helper
  behavior and stable descriptor modes for native callbacks. No live
  gameplay or hardware verification was performed.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5403-private. The other
candidates from [Note 5397](5397-game-init-line-scheduling-20270101.md)
remain uncredited.
