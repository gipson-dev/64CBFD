# Actor channel release

`dispatchActorChannelRelease` (`func_15172D80`) now emits all 63 words and 13 relocations with the original 56-byte frame. Direct indexing of the actor and selector arrays eliminates the two local pointers and the frame adjustments guarded in [Note 2058](2058-game-actor-channel-release-dispatch-guarded-match-20261103.md).

The channel selector is signed. The status helper can change it before the scene comparison. On the matching path the pending payload is read as an unsigned byte after teardown. Both arrays have fixed addresses, so indexing preserves the channel even if helpers change individual entries.

## Verification

- `scripts/verify-actor-channel-release.py` checks the unpadded IDO slot and bindings, linked Game text and data, and the sole direct Game call in `func_15018F80` including its delay slot.
- Retail and linked MIPS each passed 1,152 cases covering all words and 128 additional cases where helpers replace the selector and payload. The installed C passed 576 native32 cases at each of -O0, -O2 and -O3. All ten negative controls produced the expected mismatch exit at -O2. Helpers are modeled. Gameplay remains untested.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,960 of 5,246 direct matches. Across all sections 4,559 of 5,919 (77.02%) match without word guards. The other 1,360 C functions use 93,755 guard rows.
