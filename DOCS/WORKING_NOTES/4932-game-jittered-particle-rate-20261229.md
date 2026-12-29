# Game jittered particle rate

[spawnJitteredGroundParticles](../../conker/src/game/generated_1A20A0.c#L112) (func_15174BF0) now emits 207 of 237 words directly, up from 199. IDO loads the angular rate from a 0.01f literal. Native builds retain the mutable D_800A7174 binding. The frame remains 216 bytes with 24 relocations. The surface path still needs 30 guards. The provider can leave the ground output unwritten, so native coverage is limited to defined cases.

## Shared constants and checks

The new leading float shifts three LO16 addends for func_15175958 by four bytes. The pool test checks four floats and eight addends. All 12 mutations were rejected. Seven other neighbors retained their raw bytes. The isolated fitted object and linked ELF matched the baseline.

The particle verifier passed both padders, four GNU link layouts, 1,152 semantic cases and 72 caller cases. Native UBSan passed 351 cases at each of -O0, -O2 and -O3. The neighboring draw routine passed guest and native checks. Production rebuilt the same 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Guard accounting

The README separates guarded functions from individual rows. Of 5,919 exact conversions, 5,071 are guard-free and 848 use guards. The 75,816 rows comprise 72,965 modifications and 2,851 checks. Game has 4,448 direct matches and 798 guarded. Init has 442 direct and 50 guarded. All 181 Debugger conversions remain direct. Assembly retention is unchanged.
