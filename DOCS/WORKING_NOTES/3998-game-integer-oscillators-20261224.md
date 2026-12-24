# Three integer oscillators match directly - 2026-12-24

The three copies recovered in [Note 1981](1981-embedded-integer-oscillator-pair-match-20261101.md) and [Note 1982](1982-third-integer-oscillator-match-20261101.md) now emit the complete 60-word routines directly. Each had three remaining corrections to the stack slot used to preserve the oscillator pointer across calls.

| Callback | Source | US registration offset |
| --- | --- | --- |
| func_151AB090 | generated_1D6E80.c | 0x22E74C |
| func_150C5E0C | generated_F3270.c | 0x22E750 |
| func_150C673C | generated_F3BA0.c | 0x22E754 |

The callback clears a notification, decrements the countdown, refreshes an expired target and updates a signed rate. IDO evaluates the random draw before reading the range and minimum when the draw appears in the countdown expression. That restores the retail spill at sp+0x1C inside the 40-byte frame. Other compilers retain an explicit sequence because a provider can change both fields during the draw.

## Verification

Run `python3 -B scripts/verify-integer-oscillators.py` in the US build environment.

- Each fresh object matched all 60 words after four ordinary relocations. The verifier checks all three registrations, the C bodies and the record layouts.
- Each callback passed 1,738 modeled guest cases with no exclusions and 216 connected cases covering all 43 instructions in both original random-number providers. Six additional cases per callback stopped before division by zero. They establish the boundary only and make no claim about hardware division by zero.
- After checking that all three bodies and layouts agree, the 32-bit native harness ran the common source with 818 fixtures at each of -O0, -O2 and -O3. Nine intentionally incorrect controls were rejected per profile.
- The three complete padded objects matched production. Make recompiled all three owners. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,669 word guards across 1,784 functions and 4,131 guard-free functions.
