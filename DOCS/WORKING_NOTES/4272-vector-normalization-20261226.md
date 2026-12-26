# Vector normalization

## Game

`func_15145128` (`normalizeVectorWithLengths`) normalizes a three-component vector, optionally returning length and reciprocal length. It accepts in-place input and output. A zero squared length returns zero without writing any output.

[Note 734](734-game-vector-normalizer-match-20261002.md) recorded three frame corrections. Declaring squaredLength before the fallback reciprocal and separating the length store from the division lets IDO allocate the original eight-byte frame. All 50 words now match without corrections, including the fallback address at SP+0.

## Verification

- The [regression](../../scripts/verify-vector-normalization.py) checks the actual compiler body and compares the complete linked Game code section to the input ROM. For 128 finite vectors it checks all eight combinations of in-place output and optional scalars. All 1,024 guest cases and 1,024 native cases per profile (-O0, -O2 and -O3) passed.
- The 128 paired cases start at 0x15146288 in func_15146078 and run both calls through 0x151462B0 with staged vector pointers. They check the two normalized vectors and the shared length outputs, including a zero second vector. The rest of the caller is outside this test.
- All 85 compact neighbors kept their instructions and relative relocations. The production recipe includes three companion compilations. All 1,475 object hashes, ELF, map, binary and progress rows remain unchanged. The existing incompatible pointer assignment at game_16EE20.c line 1565 and duplicate Make recipe warnings remain.
- The linked recount remains 5,919/5,919 with zero drift. Assembly inventory remains 132. Independent verification reproduced the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,275 guarded functions use 92,647 rows. Game has 1,208, Init has 61 and Debugger has six.
