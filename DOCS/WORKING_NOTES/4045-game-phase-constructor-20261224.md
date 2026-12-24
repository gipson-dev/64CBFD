# Phase effect constructor drops seven guards - 2026-12-24

Both state copies in `func_15108850` now index the owner byte array using the displacement at 0x50 plus 0xF8. Initializing each scale before its lookup index recovers five more instruction positions. The 256-byte frame and the adjacent owner pointer and child header remain intact.

## Remaining scheduling differences

143 of 153 words now match directly after relocation, up from 136. The ten remaining guards between offsets 0x11C and 0x144 reorder the same instructions. IDO places the owner store in the call delay slot while retail writes it before setting up the child header.

## Verification

Run `python3 -B scripts/verify-phase-constructor.py` with the local n345 baseline. The table-value verifier now extracts the shared typedef separately from the callbacks.

- The verifier checks guard inputs, instruction counts, linked bytes and the sole direct caller `func_15009870` at ROM 0x36D20. The 528 guest cases cover all 153 words. The SDK32 tests passed 512 inputs at each of -O0, -O2 and -O3 with controlled providers. These checks cover allocation failures and owner reuse. Gameplay was not tested.
- Make rebuilt generated_135D00.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,235 word guards across 1,707 functions and 4,208 guard-free functions (71.14% of 5,915).
