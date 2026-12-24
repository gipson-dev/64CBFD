# Projected position callback drops 12 guards - 2026-12-24

The callback now indexes the model state using the owner byte array. Naming the height address lets IDO reuse the field in the collision call and its vertical delta. This recovers the owner addition and both floating-point register allocation sequences from [Note 2903](2903-game-projected-position-callback-guarded-match-20261205.md). The 200-byte frame, function size and all relocation sites remain unchanged.

## Remaining scheduling differences

108 of 123 words now match directly after relocation, up from 96. The remaining 15 guards reorder existing instructions in three ranges, with no insertions or deletions.

| Inclusive offsets | Operation |
| --- | --- |
| 0xEC to 0xF4 | Set up zero and load height |
| 0xFC to 0x10C | Transfer zero, subtract height and form output addresses |
| 0x120 to 0x140 | Populate the final call arguments and delay slot |

## Verification

Run `python3 -B scripts/verify-projected-position.py` with the local Note 2903 baseline under `conker/build/game-next-function-15108e10-n255-private/baseline`. The existing model loads symbol addresses from that checkpoint.

- The verifier checks the instruction multiset separately in each range, all guard inputs, the linked ELF and retail slot. The raw and retail functions passed 680 guest cases and 128 dispatcher cases. The dispatcher uses slot 8 at ROM 0x22FBD0.
- The native SDK32 checks compared both caller routes against the expected transcripts for 512 inputs at each of four compiler profiles, including LTO. The tests use controlled rotation, projection and collision helpers. They do not establish gameplay behavior or convert the assembly collision provider.
- Make rebuilt generated_135D00.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,242 word guards across 1,707 functions and 4,208 guard-free functions (71.14% of 5,915).
