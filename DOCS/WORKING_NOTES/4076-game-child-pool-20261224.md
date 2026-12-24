# Child emission callback matches without guards - 2026-12-24

The [child emission callback](3136-game-child-emission-callback-match-20261216.md) now compiles in `src/game/child_emission.c`. The existing body retains its 264-byte frame. Its eight floating-point literals start at D_800A1390. Binding that section directly removes all 16 per-instruction guards. The shared position and event types live in `include/game/event_payload.h`. The original source file boundaries are unknown.

The [extended callback](3137-game-extended-child-emission-callback-match-20261216.md) still needs 31 guards. Eight expected offsets in its compact object decreased by 32 bytes. Their replacement values stayed unchanged. All 208 words still match. The other 27 neighboring compact bodies and bindings were unchanged.

## Verification

Run `python3 -B scripts/verify-child-pool.py` with the local US image, ELF and built object. The native and IDO checks are in `tools.tests.test_game_child_emission_callback`.

- All 224 words and eight constants matched the US image. The private compact object retained its bytes and relocation order through padding. Signed low-half carries passed across nine rebased layouts. Selector entries 51, 52 and 55 and the dispatcher matched retail.
- All 92 tests passed across eight event and constructor suites and the padder relocation tests. They include the weighted parent, child allocations, descriptor holes, accumulator updates and both callback implementations. Helpers were mocked. Live gameplay and hardware were untested.
- Tools commit `26054c1e` updates two obsolete expectations for the [extended constructor](3340-game-shared-resource-acquisition-guarded-match-20261219.md). A fresh IDO compile produced 256 words with a 72-byte frame. The 54 differing offsets match the existing guard list exactly. Its full production slot matches retail.
- Make ran two compiler invocations. The production object and ELF matched the private predictions. Relative to the previous ELF, only symbol and string tables changed, with all symbol identities intact. The other 1,474 objects, map, extracted binaries, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,024 word guards across 1,663 functions and 4,252 guard-free functions (71.89% of 5,915).
