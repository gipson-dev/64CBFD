# Selector 2 attachment strip renderer - 2026-12-20

The selector 2 callback at 0x15197148 now draws a camera-facing strip through the actor's attachment history in generated_1C2C60.c. It replaces a 12-byte zero-return placeholder. See [3490](3490-game-attachment-strip-recovery-20261220.md) for the two history paths and [3493](3493-game-attachment-strip-vertex-limits-20261220.md) for the opacity and texture limits.

## Compiler and layout evidence

IDO emits the full 556 words and 312-byte frame. 157 words match directly. The other 399 require expected-word guards for register allocation and scheduling. The guards neither insert nor remove instructions. The camera address relocations move from words 46 and 48 to 45 and 46. The other 11 relocations keep their positions. Retail uses a floating move where the compiler schedule has one extra no-op. The guarded result matches all 2,224 bytes. This is a guarded match, and improving the raw compiler output remains possible.

The complete owner manifest was requalified against both compact objects. The other 68 bodies and their function-relative relocations are unchanged. The literal checker verified the six float bindings, 24 literal bytes and eight alignment bytes. No changes to the literal checker were required.

## Verification

Tools `df49ddf3` [checks the production callback, dispatcher and selector pointer](../../tools/tests/test_game_attachment_strip_15197148_study.py) against retail. Its unguarded compiler run passed under both tools import roots. The symbolic comparison checks 14 setup paths and 16 loop paths with an arbitrary loop entry state, including the taken delay load. It compares branch expressions, helper arguments, memory accesses, ordered public stores and loop state. It assumes disjoint game buffers and opaque helpers and excludes timing, exceptions and uninitialized padding. Twelve deliberate mutations were detected.

Unicorn passed 288 dispatcher comparisons with simulated helpers. A separate interpreter visited 555 of 556 positions in each stream, excluding the unreachable word 148. Native 32-bit GCC passed the original 256 fixtures at -O0, -O2 and -O3 and detected five mutations. The focused dispatcher table test passed 1,344 cases using a freshly compiled dispatcher and the production table. Its historical class setup could not run because game-effect-allocation-core-test/after.json was absent. Live gameplay and hardware were not tested.

The isolated link, Make mirror and production ELF agreed at SHA-256 `3da46a2ffb2b822fba180939ce3a438ba7644b326c264aba26d7c70a17b7a14f`. All 5,925 other named functions, 1,454 other objects and 189,088 protected data bytes were unchanged. The production recount gives 5,418 / 5,512 overall and 4,745 / 4,839 in Game. No host-port files changed.
