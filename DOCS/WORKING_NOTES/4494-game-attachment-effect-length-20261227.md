# Attachment effect length

[emitActorAttachmentEffect](../../conker/src/game/generated_1F2730.c#L22) (func_151C5280) now emits 192 of 194 words directly. The raw store at +0x1CC and reload at +0x24C use sp + 0x8C for the length sample. Both width guards from [Note 4352](4352-game-attachment-effect-guards-20261226.md) remain at +0x1C4 and +0x228.

The final call to func_151C229C uses separate draws for width, length and intensity. Inlining both float draws grew the frame to 232 bytes. Keeping width in the unused up vector and inlining only length under IDO preserves the 224-byte frame and all 20 relocation sites. Native C draws both floats explicitly before rolling intensity.

## Verification

Run `python3 -B scripts/verify-game-attachment-effect.py` and `python3 -B -m unittest tools.tests.test_game_attachment_effect` with tools revision 930b5b6f. The raw comparison and all three tests passed, including the caller at 0x150701DC and helper order.

The private [Note 3240](3240-game-attachment-effect-match-20261218.md) harness compared raw, padded, linked and retail paths over 128 cases. All helper traces matched the archived fixtures. Coverage reached 193 words, leaving word 71 unexecuted. The native 32-bit harness passed 128 cases each at -O0, -O2 and -O3 and rejected six mutations at -O2. Helpers were modeled. No gameplay or hardware test was performed.

The eight-function object and all 1,475 production object hashes matched the prior build. ELF, map, binary and progress CSV were unchanged. Duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The complete 67,108,864-byte US ROM matched with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

There are 87,855 guard rows across 1,017 Game, 57 Init and one Debugger function.
