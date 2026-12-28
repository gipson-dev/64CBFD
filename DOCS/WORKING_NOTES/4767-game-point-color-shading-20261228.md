# Game point color shading - 2026-12-28

[shadePointColor](../../conker/src/game/generated_18A8F0.c#L380)
(func_1515E278) initializes the output pointer on each base-color path.
Only the x and y parameters retain volatile qualification. The packed
record is read again for each channel because output bytes can overlap it.

The compiler now emits 111 of 113 words directly. Two existing guards at
+0x88 and +0x8C exchange the low address instructions and their bindings
for D_800DCD20 and D_800DCD23. Both the raw and fitted code have eight
relocation sites and a 96-byte frame. Only this function changed among
33 raw definitions under both compiler profiles.

[Verification](../../scripts/verify-point-color-shading.py) checks the
guard pair, live raw and fitted objects, linked code and retail bytes.

- 379 direct cases and 128 connected lookup cases per stream, plus 32
  executions across two caller windows. All 113 words were reached.
  Six instruction mutations were rejected.
- 4,608 SDK32 cases per profile at O0, O2 and O3 tested the actual color
  helper with a bounded lookup provider. Nine source mutations failed at
  O2, including caching the packed word across aliased stores.
- The fitted object and ELF stayed identical. Checks covered 1,475
  production objects, 20,292 symbols, 836 native aliases and 132 retained
  assembly entries. All 5,919 linked functions match.
- The complete 67,108,864-byte US ROM verified against SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.
