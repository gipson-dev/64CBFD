# Game timed oscillation

[Note 2042](2042-game-timed-oscillation-transition-guarded-match-20261103.md) established the callback behavior. The table entry at US offset `0x22E394` selects `func_151B9214` (`updateTimedOscillation`). The constructor and callback share the state definition at owner offset `0x170`.

Once the timer expires, both rates of approach use `0.0234f` (bits `3CBFB15B` at US offset `0x24F024`). This follows nine preceding literals. Isolating the callback lets IDO emit a zero-addend pool reference, which the existing literal-object rule binds to `D_800AA564`. All 63 instructions, the 32-byte frame and eight relocations are preserved with zero word patches. Make checks the pool and the two references before padding. A recompile with `0.0235f` failed the check.

## Verification

Run `python3 -B scripts/verify-timed-oscillation.py` from the checkout with the project test dependencies. The older guard suite already failed in predecessor reconstruction on the parent checkout. This script reuses its guest and native oracles independently of that setup. Guest replay covered every instruction in 2,048 cases with variable memory inputs. Native C assumes the retail constant and passed 256 cases each at -O0, -O2 and -O3. Incorrect scale, timer and return controls were detected. No live gameplay test was run.

Focused Make reproduced all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly inventory retained 132 slots. Independent US ROM verification matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

There are 1,249 guarded functions across Game (1,186), Init (59) and Debugger (4), using 92,423 rows.
