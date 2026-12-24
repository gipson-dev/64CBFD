# Animation effect dispatch matches without guards - 2026-12-24

Moving the [command 0x4E dispatcher](3032-game-animation-effect-dispatch-match-20261214.md) next to its sound handler places its 14-entry table first in the compiler object. The existing jtbl_80099D54_game mapping now resolves the load at +0x24 directly. All 154 words match with a 40-byte frame.

The three launch tables follow at offsets 0x38, 0x7C and 0xBC. Their existing guards now expect those input offsets and retain the same retail targets. Comparing all 328 functions by symbol found only four changed load offsets and identical relative relocations. All 65 switch entries retained their destinations relative to the owning functions. The rest of the compiler pool stayed identical, as did the complete padded object.

## Verification

Run `python3 -B scripts/verify-effect-dispatch.py` with the local US image, ELF, Note 3032 baseline and 32-bit toolchain.

- The verifier checks the 14 linked dispatch destinations, three launch table inputs, animation walker, dispatcher and both linked launch functions.
- All 154 dispatcher instructions were reached. Each of the retail, raw and linked streams passed 730 cases, including 365 through the animation walker. They also agreed at 236 interrupted memory accesses.
- Native checks passed 720 cases each at O0, O2 and O3, including 355 through the caller. All 18 negative control runs detected their changes. Effect callbacks were modeled. No gameplay or hardware test was run.
- Make rebuilt game_981E0.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,205 word guards across 1,688 functions and 4,227 guard-free functions (71.46% of 5,915).
