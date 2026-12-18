# 3207 - Camera oscillation envelope

The retail caller `func_15122C5C` passes the camera in the delay slot of the call at `0x15122FCC`. The routine indexes an envelope record using the byte at offset 0x23D and draws a random sign before checking for an inactive timer, completed phase or camera flag 0x80000. Skipping the draw for disabled envelopes would change the random sequence.

The four sine samples use the current amplitude and time. The routine then advances attack, decay, hold or release. With the mode enabled, the phase advances only from the expected preceding state. The release comparison is strict. At the final endpoint the reset helper sets elapsed time to -1 before the unsigned tick increment. Past the endpoint, or with a negative amplitude, the routine sets phase 5.

## Verification

- IDO produced 242 executable words with a 40-byte frame. Sixteen expected-word checks normalize floating-point register allocation and multiply operand order. Two checks retain low-half relocations. The other 226 words are unchanged. All 32 relocation sites and five independently linked symbol placements agree. The final two words are zero alignment padding.
- The adjacent reset and preset functions use the renamed fields and still produce identical code. The random generator, sine helper and reset helper matched in the production ELF before installation.
- The guest harness ran 2,048 cases against retail, compact and padded code. It executed the caller's jump and delay slot and the original reset routine, modeling the random result and sine calculation. It visited 236 executable words. Three duplicate delay-slot operations and three instructions for negative unsigned conversion were unreachable in these cases.
- The 32-bit native harness replayed helper results, compared sine inputs, verified all 26 words of the selected record and checked that the three other test records stayed unchanged. All 2,048 cases passed at each of three optimization levels. Six deliberate mutations were detected. Full caller execution, hardware NaN behavior and gameplay remain unverified.
- Private and production Make builds matched the predicted ELF. All 1,454 other objects, 5,947 other named function bodies and 189,088 protected data bytes stayed fixed.
- Production ELF SHA-256 is `eec41949b6e1ecc40ee6da3e6b185582b7ef1304b8793cade468fc3d9fb49589`. Private archive `osc-qualified.zip` has SHA-256 `14d6ae47758d49096740ca74260c2fb1d2dd5dc646f85ef00a4d63f483705b86`.

## Handoff

The production recount gives 5,171 / 5,527 total (93.56%) and 4,498 / 4,854 Game (92.67%). Init and Debugger remain exact with zero address drift. Another 80 matches reach 5,251.

The caller `func_15122C5C` remains a zero-return placeholder with a commented draft. Check its retail arguments and downstream calls before replacing it.
