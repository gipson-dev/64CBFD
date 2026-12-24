# Alternate point emitter matches directly in C - 2026-12-24

Passing `(s32)(u8)mode` and multiplying by `(f32)2` removes two locals. The result matches the 88-byte retail frame and all 89 instructions. In the private comparison a bare `2.0f` produced a shorter routine. Keeping the multiplier local left two spill differences.

## Guard-free count

The production function list contains 5,915 distinct C names. Joining it to the word guard table gives 412 of 492 Init, 3,556 of 5,242 Game and 173 of 181 Debugger functions without guards. All 1,774 guarded names belong to this list. Reaching 75% at the same denominator requires another 296 direct matches.

## Verification

- Run `python3 -B scripts/verify-point-emitter-150bed4c.py` after linking. The verifier compares bound IDO output, the actual padded owner and the US ROM. It checks the callback pointer and count at 0x22EC04 and probes both candidate mode slots independently.
- The two dispatcher windows passed 320 cases. The guest suite exercised all 89 words with 16,384 cases per stream. The native 32-bit harness passed 5,120 cases per profile at -O0, -O2 and -O3. Helper calls are modeled. These checks do not establish hardware floating-point exception behavior or gameplay.
- Make rebuilt one owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,596 word guards across 1,774 functions and 4,141 guard-free functions (70.01% of 5,915).
