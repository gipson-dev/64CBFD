# Owner link event direct match

handleOwnerLinkEvent (func_150EF910) emits all 79 words and both relocation sites directly from generated_11C2B0.c. In command 0x2D the first comparison now assigns the prior endpoint in the condition and compares against the live link. IDO emits retail's branch operand order at offset 0x94 without the last guard. The second link still observes event changes when records overlap.

## Verification

Run python3 -B scripts/verify-game-owner-link-event.py under WSL. The verifier compiles the owner using the Make recipe and checks the raw slot, relocations, installed object, ELF and original ROM.

- Each guest stream passed 2,240 command cases covering 77 reachable words. Duplicate words 36 and 58 are included in the byte comparison.
- 504 overlapping cases per stream and 1,488 fault boundaries across the three streams passed, including 208 delay slot boundaries.
- The original category dispatcher passed 2,048 cases per stream. The 576 connected cases per stream covered all 48 release and detach helper words.
- Native SDK32 passed 38,912 cases each at -O0, -O2 and -O3 with UBSan and 11 effective negative controls. Overlapping records are tested in the guest only. Destructor and fallback behavior is modeled.
- The directional emitter func_150E68B0 retains both guards. Changing integer zeros to floating literals shortened the function and failed to preserve the original schedule.

The independent object including its 43 neighbors and the private ELF were byte-identical to the baseline. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,342 remaining guards cover 1,088 Game, 57 Init and one Debugger function.
