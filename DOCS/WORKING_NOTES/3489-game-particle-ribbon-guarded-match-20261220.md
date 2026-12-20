# Selector 7 particle ribbon renderer - 2026-12-20

The renderer at 0x150B4710 now uses the particle owner, auxiliary data and 36-byte records maintained in generated_E1280.c. The signed count gate, allocation failure, overlapping fades, endpoint selection, cross products, zero-width normals, opacity and seam copies are described in [3487](3487-game-particle-ribbon-recovery-20261220.md). The implementation keeps the safe ring wrap from [3488](3488-game-particle-ribbon-frame-20261220.md).

## Compiler differences

Sharing the signed 0x4000 texture base across the vertex pairs let IDO read width through a3 at word 275 and copy the previous alpha from a0 to v0 at 286. Both normalization branches now match. A dedicated forward index avoids rereading the flags when the forward fade is disabled. This sacrifices one direct word compared with the 268-word trial.

IDO emits 596 words with the retail 288-byte frame. After binding, 267 words match directly. The other 329 use expected-word guards with no insertions or omissions. Four relocation sites move for the camera and material address pairs. All 13 relocation targets and all nine neighboring functions survived. The linked slot matches retail ROM [0xE1BC0, 0xE2510).

The setup comparison covered 67 symbolic paths including arbitrary loop states at the two fade headers. It checked branch predicates, stores, reads as a multiset, loop-carried state and helper arguments. The private sync byte is independent of the reordered input reads. Beyond word 152, the [tools regression](../../tools/tests/test_game_ribbon_150b4710_study.py) checks the entire drawing region after rotating t3 through t9, remapping four temporary float registers in each normal, swapping four address-add operands, and reordering the independent phase load and two pairs of zero assignments. No floating arithmetic was reassociated.

## Verification

Tools 68ae1398 verifies the production caller, selector pointer and renderer against retail and compiles the unguarded owner. Both tools import roots passed. The original dispatcher with simulated helpers ran 256 Unicorn comparisons against raw IDO. The separate interpreter visited 595 words in each stream. Word 183 is unreachable. Ten guest mutations and five native mutations were detected. Native32 GCC passed all 256 fixtures at -O0, -O2 and -O3. The focused callback table test passed all 1,344 cases. Live gameplay and hardware remain untested.

The isolated link, Make mirror and production ELF agreed at SHA-256 `e29590b131e1c4d066cd8f5086f0475f09354294695a2fc2ecd3909b90fc5671`. Two reordered symbol records were reconciled by named definition and full string-table accounting. All 5,925 other named functions, 1,454 other objects and 189,088 protected data bytes were unchanged. The production recount gives 5,417 / 5,512 overall and 4,744 / 4,839 in Game. No host-port files changed.
