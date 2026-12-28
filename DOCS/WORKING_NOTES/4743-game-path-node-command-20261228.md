# Game path node command - 2026-12-28

[dispatchPathNodeCommand](../../conker/src/game_A28B0.c#L2073)
(func_1507B974) now emits all 53 words and 17 relocation bindings
directly with the existing IDO profile and 24-byte frame. This retires
all 31 guards from [Note 1834](1834-path-node-command-gate-match-20261029.md).

Read the unsigned selector through the current actor global before
selecting the actor. Keep zero as the current actor and use one-based
slots otherwise. The row lookup and both eight-byte advances now form
one address expression. The key is an unsigned halfword at byte six.
An equal key toggles bit zero before testing the updated command flag.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-path-node-command.py` from
the repository root in the configured Linux environment. The regression
compares a fresh compiler object to the fitted body, rejects any guard,
independently links the function and checks the linked US slot, opcode
0x44 registration and 29-word dispatcher window against retail.

- All 53 instructions were reached in 7,488 guest cases. The original
  dispatcher window passed 1,728 cases including script redirection and
  skipped opcodes. The downstream provider is modeled.
- SDK32 passed 10,368 cases and eight source controls per optimization
  level at -O0, -O2 and -O3. The alias check reports 816 distinct names.
- All 209 neighboring raw bodies and bindings were unchanged. Existing
  unrelated pointer diagnostics and duplicate Make recipes remain.
- The independent fitted object and ELF matched the previous build byte
  for byte. Production retained all 1,475 object hashes, 20,292 symbols,
  map, binary and progress CSV. All 5,919 linked functions match with
  zero drift. The assembly inventory retains 132 entries.
- The complete 67,108,864-byte US ROM verified against SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.
