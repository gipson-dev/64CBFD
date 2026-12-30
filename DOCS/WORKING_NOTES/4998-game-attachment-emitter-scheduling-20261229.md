# Game attachment emitter scheduling

[updateBoneAttachmentEmitter](../../conker/src/game/generated_1BA1D0.c#L2059)
is the native name for `func_15190898`. Explicit comparisons for expired
children and an empty free list change IDO temporary registers and branch
scheduling. The raw routine retains its 392-byte frame and all 36 relocation
sites. Compared with [Note 3455](3455-game-attachment-emitter-match-20261220.md),
18 words now match directly and six new guards are needed, including the
branches at zero-based indices 154 and 156. Direct matches rose from 219
to 231 of 449 words.

Run `python3 scripts/verify-bone-attachment-emitter.py` from the repository
root with the US build and Unicorn available. The check recompiles the owner,
verifies the ledger, callback at 0x8008BB28 and linked bytes, then compares
raw and retail execution across 1,024 cases. The fixtures exercise one to six
anchors, mixed expiry, creation failure, height rejection, missing bones,
tag mismatch and disposal with eight simulated helpers. Inverting expiry
or the empty-tail check diverged in cases 6 and 0 respectively.

The linked spawn and detach test passed. The private 32-bit native harness
passed 1,024 cases each at -O0 and -O2 and rejected both inverted conditions.
The other 60 functions in all three owner profiles stayed unchanged.
The production rebuild preserved all 1,475 object hashes, ELF, map, binary
and progress CSV. All 5,919 converted functions match at link time. The
67,108,864-byte US ROM passed with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
