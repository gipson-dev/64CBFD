# Game attachment burst - 2026-12-28

[emitAttachmentBurst](../../conker/src/game/attachment_burst.c#L63) (func_150F0A24) now emits all 114 instructions directly. All 83 guards were removed.

As in Note 4636, the radius and coefficient fields are initialized with the other floating-point fields. The short ranges and header values follow in layout order. The first two floating-point fields share the 14.88f literal at D_800A1854. The separate unit isolates it from the other two pools in the owner. Portable code still samples the live coefficient once. The caller and callback share the position union in game/attachment_position.h.

## Verification

Run [verify-attachment-burst.py](../../scripts/verify-attachment-burst.py) in WSL after building the US image.

- Raw IDO, after literal binding, matches the independently assembled original and the fitted body across 456 bytes and seven relocation sites. All 42 other main-unit functions retain their bodies and relative bindings.
- The Note 2848 models exercised 768 cases on each of five streams, all 114 instructions and 124 access cuts on the four reference streams. Native tests passed 768 cases per optimization profile at -O0, -O2 and -O3. The archived models report their own historical installation flag. This verifier reads the current split sources and production object.
- The Game code scan found one direct call from func_150EEE00 at 0x150EEF28. The parent passed 160 cases with 144 nested calls. Sixteen factory cases checked 172 child emissions. Random number, vector and allocation providers were modeled. No gameplay or hardware test ran.
- The fitted object was byte-identical. Focused Make preserved all 1,475 production object hashes, the ELF with 20,292 symbols, map, binary and progress CSV. Existing pointer and duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 82,913 to 82,830 rows across 968 guarded functions (912 Game, 55 Init and one Debugger). Functions without guards rise to 4,334 of 5,246 Game (82.62%) and 4,951 of 5,919 overall (83.65%).
