# Source trail particle emitter matches directly - 2027-01-02

[func_150F1170](../../conker/src/game/generated_11C2B0.c#L1146)
now uses the native name emitSourceTrailParticles. The corresponding
loop in func_151D4794 supplied a useful lifetime pattern. Sample the
speed once after positioning each particle. Keep that sample and the
two random flag values local to the emission block. Combine the two
flags before merging them into the packet. The random draw order and
allocation failure path are unchanged.

IDO now emits all 290 words in the 312-byte frame, including the two
multiply gaps formerly inserted by the padder. All 16 guards were
removed. All 36 relocation sites match after mapping the 16 local
literal references to D_800A1878. The remaining 41 raw functions,
literal pool, complete fitted object and 1,502 tracked object hashes
were unchanged. The private ELF and binary match production. The
map matches after normalizing private paths.

Run `python3 -B -m unittest tools.tests.test_game_source_trail` after
building. The test reads EffectRayVector from its shared attachment
header and requires an empty guard list. It checks the callback table,
dispatcher, literal pool and linked slot. The guest oracle exercised
1,964 cases and 285 reachable words. Native32 ran 257 cases at each
of -O0, -O2 and -O3. These checks cover the emitter in isolation.

All 5,919 linked functions matched. The US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
