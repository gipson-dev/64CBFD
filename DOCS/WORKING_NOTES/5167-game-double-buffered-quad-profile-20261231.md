# Game double-buffered quad compiler profile

[drawDoubleBufferedQuad](../../conker/src/game/generated_13AE20.c#L188)
(`func_1510E120`, Note 2994) renders a textured quad from one of two
matrix and vertex banks. Only this function uses the second IDO build
with `-Wo,-no_const_in_reg,-nordstore`. Its C body is unchanged.

- The 154-word routine retains its 40-byte frame. The primary, paired
  and fitted objects have 15, 19 and 17 relocation sites respectively.
  After binding, 48 words recover their retail values. Word 104 and
  words 137 through 145 now need guards. The net saving is 38 rows.
- [Tools dcc93ffc](../../tools/tests/test_game_paired_schedules.py)
  checks both profiles, the selected offsets, the fitted object, ELF
  and ROM at 0x13B5D0. The angular channel regression tests also passed.
- The independent guest model agreed with retail, raw paired and fitted
  streams for 1,960 cases each, covering 153 of 154 words per stream.
  The archived native harness used an identical renderer definition.
  It passed 1,444 direct and 130 caller cases per profile at -O0, -O2
  and -O3 and rejected 15 mutations. Active native records are limited
  to valid kinds 0 and 1. Gameplay and hardware were not tested.
- The complete owner, all 1,475 production object hashes, ELF, map,
  binary and progress CSV remained identical. All 5,919 converted
  functions matched with zero drift. The 67,108,864-byte US ROM retained
  SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Native names,
  Debugger floating-point checks and assembly retention passed.
