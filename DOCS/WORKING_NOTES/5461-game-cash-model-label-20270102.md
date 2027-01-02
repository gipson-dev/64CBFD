# Cash model and label - 2027-01-02

[createCashModelAndLabel](../../conker/src/game/generated_203E20.c#L181)
(func_151D6BFC) now emits all 153 words and nine relocations directly.
Scoping state to the event branch restored the missing delay slot and
four branch displacements. An IDO-only label after model submission
restored the order of four instructions during text setup. The 168-byte
frame and the six neighboring functions stayed unchanged.

The [verifier](../../scripts/verify-cash-model-label.py) compares fresh
compiler output against the fitted object and checks the linked slot and
sole direct call against retail. With --providers, 132 guest cases covered
every instruction and 132 native cases passed at each of O0, O2 and O3.
These tests used fixtures and did not exercise live gameplay.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, binary, map and progress CSV.
All 5,919 linked functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
