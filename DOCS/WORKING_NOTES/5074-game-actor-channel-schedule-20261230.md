# Game actor channel schedule

[applyActorGroupChannels](../../conker/src/game/generated_49D30.c#L1473) (func_1502178C) checks each channel's active count before processing its descriptor. IDO folds the jump to that check. The raw routine now matches 157 of 395 words, up from 132. All 238 remaining guard sites were guarded before this change.

## Verification

- The [guest model](../../tools/tests/game_actor_channel_apply_1502178c_match_model.py) checked 152 cases each for retail and raw code. The private replay reached 384 instruction addresses. The fitted stream was identical to retail.
- [Caller tests](../../tools/tests/game_actor_channel_apply_1502178c_match_callers.py) checked 156 cases across 13 original windows with all three streams. These cover the calls and surrounding instructions, not complete parent executions.
- The [native harness](../../tools/tests/game_actor_channel_apply_1502178c_match_native.py) checked 78 vectors through three invocation paths at -O0, -O2 and -O3. All nine negative controls were detected. The current collision wrapper requires newer pointer types than the harness declares. The native test therefore used its frozen integer-argument wrapper with the new actor routine. Guest vector generation verified the current linked wrapper against retail.
- The other 55 raw functions matched their previous outputs in all three owner profiles. The assembled object and independent ELF matched the baseline. Production retained all 1,475 object hashes, ELF, map, binary and progress CSV.
- All 5,919 converted functions matched without drift. US ROM verification retained 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC-port code changed.
