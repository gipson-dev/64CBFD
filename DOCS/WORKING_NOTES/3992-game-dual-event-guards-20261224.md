# Dual event dispatchers need eight fewer guards - 2026-12-24

The callbacks `func_151AA17C` and `func_151AA210` in `generated_1D6E80.c` copy the target at owner+0x18 and code at owner+0x1C into a stack record. Both pass the same record to `func_15147D64` and `func_151494E0` with selector 10, then forward the owner to `func_1519F3B8`. The US image references the callbacks at file offsets 0x22FAB4 and 0x22FAC0.

Naming the target before the record recovers the v0 target and t6 code registers. Declaring the retained pointer after the record moves its spill from sp+0x24 to sp+0x18. The record remains at sp+0x1C in the 0x28-byte frame. Each function now emits 15 of 21 words in place. The remaining six guards reorder two groups of instructions at offsets 0x04 through 0x10 and 0x20 through 0x24. All three call relocations are unchanged.

## Verification

Run `python3 -B scripts/verify-dual-event-dispatch.py` in the US build environment with Unicorn. The verifier checks compiler output, guard offsets, instruction multisets, callback references and both 84-byte retail ranges.

- Per callback, 80 raw and 80 retail guest cases checked the selector, frame, record fields, untouched padding, return and owner forwarding. Stubbed calls clobber temporary registers and can change the record and owner. The second receiver must see the first receiver's edits. The test covers the call boundary, not the internals of the receivers.
- Each of -O0, -O2 and -O3 passed 512 native 32-bit UBSan cases covering every code byte for both functions.
- Private compilation preserved symbol metadata and relocations. The full 41-function padded object matched production. Make rebuilt one owner and all 1,475 object hashes, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes stayed identical.
- All 541 original inventory slots were verified, with 136 retained assembly slots. All 5,915 linked C functions match. The rebuilt 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,752 word guards across 1,796 functions. The guard-free count remains 4,119.
