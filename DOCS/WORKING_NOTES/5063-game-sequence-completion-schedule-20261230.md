# Game sequence completion schedule

[Sequence completion](../../conker/src/game/generated_49D30.c#L805) now emits 115 of 127 words directly, up from 89. IDO folds the jumps after the event submission and at the start of the no-scene branch. The routine retains its 72-byte frame and 62 relocation sites. The remaining 12 guards cover scene selection and call preparation.

## Verification

- The [verifier](../../scripts/verify-sequence-completion.py) pins the new raw bytes and relocation digest and checks every remaining guard. The optional `--dataflow` mode requires the historical private baseline. It checked all 26 paths and visited all 127 words in both streams.
- As in [Note 4939](4939-game-sequence-scene-byte-20261229.md), a provider that changes a different requested scene to 0x25 can expose an undefined saved scene. Those cases have binary evidence only. The ordinary guest replay ran 1,408 cases on retail, raw and fitted code. All three caller windows passed 864 cases combined, plus 12 branch skips.
- Native replay ran 12,672 calls across -O0, -O2 LTO and -O3 LTO. The tests model provider effects. No gameplay or hardware run was performed.
- All 55 neighboring raw functions remained unchanged in each of three owner profiles. The private object and ELF matched the baseline. Production Make preserved 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

All 26 removed rows modified instructions. Guard-free coverage remains 5,086 of 5,919. No handwritten assembly or host code changed.
