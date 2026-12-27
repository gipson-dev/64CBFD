# Actor render dispatch

dispatchActorRender (func_1502C974) now emits all 176 words and 28 relocations directly. [Note 1218](1218-game-actor-render-dispatch-byte-match-20261010.md) documented the former 177 guard rows.

The declaration order and direct owner lookup restore the 88-byte frame. The tier, parameters, matrix and original cursor now occupy the retail stack slots. The view bit follows MIPS shift semantics, with an explicit five-bit count on portable builds. The callbacks still receive the original view or its required halfword conversion. Mode four calculates the scaled alpha before loading the matrix. Overflow restores the incoming cursor after submission and preserves the writes.

## Verification

Run `python3 -B scripts/verify-actor-render-dispatch.py` under WSL. The [verifier](../../scripts/verify-actor-render-dispatch.py) compares fresh IDO output, production relocations, linked code and retail bytes.

- 4,768 guest cases cover 2,160 semantic paths, 2,228 factor and cursor limits, 64 callback mutations, 60 connected helper cases, 144 private aliases and 112 runs of the complete parent. Another 590 fault points preserve the memory and event prefixes. The unreachable move at index 171 matches statically.
- Each native SDK32 profile ran 1,491,048 cases with bounded helper models and undefined behavior traps at -O0, -O2 and -O3. The harness rejected changes to the alpha threshold and rollback condition.
- The private 38-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,722 guard rows cover 1,070 Game, 57 Init and one Debugger function.
