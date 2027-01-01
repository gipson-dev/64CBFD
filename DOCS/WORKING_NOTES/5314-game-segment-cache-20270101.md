# Segment cache distance sampling

[buildSequenceSegmentCache](../../conker/src/game/generated_49D30.c#L1196)
(`func_15020878`) uses the unrolled owner profile. The default compact
profile produces 336 words. The selected profile produces 403, exactly
the retail length. An IDO-only label separates the X delta from its
square. Nine guards disappeared and one was added at 0x438. The compiler
now matches 76 words directly, up from 68. The 288-byte frame, nine raw
relocation sites and 55 neighboring definitions stayed unchanged.

The [symbolic test](../../tools/tests/game_segment_cache_15020878_match_proof.py)
checks both forms of the zero-distance branch. With BC1TL the zero path
loads the pointer in the delay slot. The other path executes the same
load after SQRT.S and ADD.S. The test requires those exact instructions
and identical loads. Both compiler schedules passed and four altered
instructions failed independently. The proof assumes ordinary disjoint
storage and excludes floating-point traps.

The guest fixture compared 2,880 cases using the coordinate helper.
Both streams visited 402 of 403 words. Native SDK32 checks passed 152
cases each at -O0, -O2 and -O3. No hardware test was run.

Production Make preserved all 1,475 object hashes, ELF, binary, map and
progress CSV. Guard counts, native names, Debugger floating-point checks
and assembly retention passed. The 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
