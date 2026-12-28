# Game sequence event scan - 2026-12-28

[scanSequenceEventsAndSubmitColors](../../conker/src/game/generated_49D30.c#L516)
(func_1501DAAC) reads the live count and record table by slot and index.
It tests the record before forming the command address at +0x18. All six
queries share that address even if a provider changes the record table.
Each improving signed result selects a color, with -1 as the initial sentinel.

IDO emits all 219 words directly with a 128-byte frame. All 38 relocation
sites have the expected bindings. The raw relocation ordering differs from
the assembler's ordering. The final object and ELF match the prior files
byte for byte. Only the target changed among 56 raw definitions in each
of the three compiler profiles for this source.

[Verification](../../scripts/verify-sequence-event-scan.py) checks the
live compilation and the 473-word setup caller against the US reference.

- 2,568 guest scans exercised all 219 words and five provider mutations.
- 484 setup runs made 392 calls to the scan boundary.
- 96 native cases passed per profile at O0, O2 and O3. Seven deliberately
  incorrect variants failed at O2, including a cached count and a second
  command address lookup.
- 1,475 production objects and 20,292 symbols checked. All 5,919 converted
  functions match and 132 assembly entries remain.
- The 67,108,864-byte US ROM passed SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.
