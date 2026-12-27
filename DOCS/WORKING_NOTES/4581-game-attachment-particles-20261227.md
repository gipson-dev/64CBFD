# Game attachment particle scheduling

[updateAttachmentParticleRing](../../conker/src/game/generated_1CA420.c#L265) (func_1519D454) now has 2 guarded words, down from 14. Scoping the four interpolation steps to the emission phase restores both loads of the 36-byte particle stride and their surrounding schedule. The 248-byte frame and all 12 relocation sites remain intact.

The first trial also changed 214 raw positions in the [strip renderer](../../conker/src/game/generated_1CA420.c#L402), including 81 guarded positions. Moving its particle pointer into the successful vertex allocation block restores the original compiler output. All 22 other functions in this translation unit retain their prior raw bytes and bindings.

The two remaining guards cover words 297 and 298. IDO uses a branch-likely with the cursor load in its taken delay slot. Retail uses an ordinary branch to the same load with a nop delay slot. Both execute the load once on a taken backedge and skip it on exit.

## Verification

- Run `python3 -B scripts/verify-attachment-particles.py` under WSL. The verifier compares fresh compiler output, the fitted object, linked slot and retail bytes. All 16 paired guest runs agreed on helper calls and the complete 16 KiB effect fixture. The neighboring renderer retained its bound fingerprint and passed dispatcher replay.
- The local native v59 harness ran 2,462 cases per profile at -O0, -O2 and -O3 with the current producer body, updated field names, a phase byte overlay and the observed retirement wrapper. These historical fixtures are local and separate from the checked-in guest verifier.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,331 guard rows remain across 941 Game, 56 Init and one Debugger function.
