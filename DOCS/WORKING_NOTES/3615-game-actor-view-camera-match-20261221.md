# 3615. Actor-view camera transition, 2026-12-21

The mode 0x100 branch of `func_151283B8` calls `func_15120158(struct108 *camera)` for its side effects. This replaces the zero-return placeholder in `generated_14D110.c`. The routine enters the view, follows actor and stick input, and restores the saved view. Timer expiry on entry and exit bypasses the shared offset update. Type 52 applies horizontal input twice. The controller latch suppresses input in the initial direction.

## Matching evidence

- IDO emitted 1,228 words with a 176-byte frame. Comparing the bound output at the same offsets gives 823 identical words. A separate comparison accounts for 1,224 corresponding instructions by mapping stack slots, temporary registers and branch displacements. The two remaining jump sequences reload the camera state before branching in retail. One has an idle delay slot and the other preloads the view pointer.
- The padder applies 207 checked rows, including two insertions. The resulting 1,230 words match all 4,920 bytes at ROM 0x14D608. All four neighboring functions retain their payloads and relocations. Tools commit `df0a9e56` includes the derivation and replay scripts under `tools/experiments/game_camera_15120158_*`.
- 2,048 MIPS comparisons reached all 37 call sites. The native 32-bit UBSan runs at -O0 and -O2 each matched 6,787,236 bytes of callback arguments and camera, view and controller state. Helpers use controlled responses. These checks do not establish live gameplay or hardware behavior.
- Independent prediction, isolated Make and production agree on ELF SHA-256 `657b3a835b09c86cb5c085f3df52ea69cefeaa7380e7b5708070aa36ae2a63ad`. All 5,914 other function bodies and addresses and 189,088 protected bytes across 720 owners were unchanged. The link input audit covered 1,455 objects. Only the camera owner rebuilt after verifying the ledger additions were confined to this function and restoring the ledger's prior timestamp.
- Production recount gives 5,500 / 5,510 overall and 4,827 / 4,837 Game. Init and Debugger remain fully matched. This decompilation change has no runtime port acceptance claim.
