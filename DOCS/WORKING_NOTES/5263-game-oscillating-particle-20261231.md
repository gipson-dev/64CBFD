# Oscillating particle constructor - 2026-12-31

[spawnOscillatingParticle](../../conker/src/game_2062D0.c#L1098)
(func_151DB5D0) reuses a flag temporary once the damping bit is stored
in the extra particle state. The lifetime bit is computed after both
random render draws. A lifetime of -1 still selects 300 ticks, a period
of one and a cleared timer bit.

Direct matches rose from 220 to 228 of 235 words. The seven remaining
guards move the first draw's spill and reload from stack offset 0x28
to 0x20 and exchange v0 and v1 through the lifetime and oscillation OR.
The 192-byte frame and 22 relocation sites are unchanged.

## Verification

- [Constructor verifier](../../scripts/verify-oscillating-particle.py)
  checks fresh IDO output, all seven instruction pairs and the linked
  slot. It exercises the flag sequence for 60 cases each in raw, fitted
  and linked MIPS code. The full native constructor passed 160 cases and
  rejected three mutations at each of -O0, -O2 and -O3.
- The directional impact caller passed 120 guest cases and 120 native
  cases per profile. All 61 neighbors retained compact code and bindings.
- All 1,475 production objects, ELF, map, binary and progress CSV matched
  their snapshots. All 5,919 converted functions matched without drift.
  The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
