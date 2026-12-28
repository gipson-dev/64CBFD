# Game attachment matrix effect - 2026-12-28

[spawnAttachmentMatrixEffect](../../conker/src/game/generated_F5800.c#L127)
(func_150C8730) selects the second matrix when the buffer byte is zero.
An explicit byte offset based on sizeof(Mtx) and a direct angle conversion
let IDO reproduce the 192-byte frame and all 104 words without seven guards.
Only this function changed among the 19 raw owner definitions.

[Verification](../../scripts/verify-matrix-attachment.py) compares raw and
fitted code with all 13 relocations, then binds both against the live ELF
and checks the reference bytes at 0xF5BE0.

- 624 guest cases per stream, 141 fault prefixes and six negative controls.
  The guest cases exercised 103 words. All 104 were compared statically.
- 48 callback window executions cover table index 10 and the boolean result.
- 148 SDK32 cases each at O0, O2 and O3 with five negative controls at O2.
- 1,475 production objects and 20,292 symbols checked. The ELF stayed
  identical and all 5,919 converted functions match. The 132 assembly
  entries remain unchanged.
- The 67,108,864-byte US ROM passed SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.
