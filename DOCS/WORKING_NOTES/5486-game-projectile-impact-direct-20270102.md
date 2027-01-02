# Projectile impact

At f1d4a8919 the only guarded instructions in func_151D4DAC were the
health load, nonzero branch and delay-slot copy at +0x1D8 through +0x1E0.
The applyProjectileImpact alias describes the handler called by the moving
trail and collision paths in generated_124920.c and generated_1EF500.c.
The nine arguments retain the projectile_impact.h interface.

The IDO-only signed promotion and assignment preserve the register copy.
IDO emits one byte load. Native C takes the direct snapshot. The signed
threshold uses the snapshot and the decrement updates the actor in place.
No call or store intervenes between the snapshot and the threshold.
An actor already dead still receives the impact effect.

## Verification

- All 231 words and ten relocations match the former guarded control.
  The 27 neighboring compact definitions and padded object are unchanged.
- [Direct test](../../scripts/verify-projectile-impact-direct.py) checks a fresh
  IDO body against both images. It covers all 256 health values, three
  actor IDs and four contact modes. The 3,072 guest cases check a single
  health read, callback order, damage flags, final health and stack recovery.
  The same case grid passed native SDK32 UBSan at -O0, -O2 and -O3.
  Providers are stubbed. These checks do not cover gameplay or real hardware.
- The private link reproduced the ELF and binary. Production preserved all
  1,475 object hashes, ELF, binary, map and progress CSV. The recount matched
  all 5,919 functions. Native names, guard counts, Debugger floats and
  assembly inventory passed. The 67,108,864-byte US ROM matched SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.
